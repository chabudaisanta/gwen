#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <iterator>
#include <limits>
#include <set>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "gwen/types.hpp"

namespace gwen {

/**
 * @brief 整数の集合を、互いに重ならず隣接しない半開区間で管理する。
 * @tparam T bool と cv 修飾型を除く整数型。既定は i64。
 */
template <std::integral T = i64>
    requires (!std::same_as<T, bool> && std::same_as<T, std::remove_cv_t<T>>)
class IntervalSet {
    using Set = std::set<std::pair<T, T>>;

public:
    /** @brief 半開区間の左端と右端の組。 */
    using value_type = std::pair<T, T>;

    /** @brief 区間を左端順に走査する読み取り専用イテレータ。 */
    using const_iterator = typename Set::const_iterator;

    /** @brief 区間の長さを表す、座標型に対応する符号なし整数型。 */
    using length_type = std::make_unsigned_t<T>;

    /** @brief 空集合を構築する。 */
    IntervalSet() = default;

    /**
     * @brief 半開区間 [left, right) を追加し、重なる区間と隣接する区間を結合する。
     * @param left 区間の左端。
     * @param right 区間の右端。
     * @pre left <= right
     * @return 新たに集合に加わった整数の個数。
     */
    length_type insert(T left, T right) {
        assert(left <= right);
        if (left >= right) return 0;

        auto first = intervals_.lower_bound({left, std::numeric_limits<T>::lowest()});
        if (first != begin() && left <= std::prev(first)->second) --first;

        auto last = first;
        length_type covered = 0;
        while (last != end() && last->first <= right) {
            right = std::max(right, last->second);
            covered += length(last->first, last->second);
            ++last;
        }
        if (first == last) {
            intervals_.emplace_hint(last, left, right);
            return length(left, right);
        }

        left = std::min(left, first->first);
        const length_type added = length(left, right) - covered;
        if (added == 0) return 0;

        const auto remaining = std::next(first);
        auto merged = intervals_.extract(first);
        intervals_.erase(remaining, last);
        merged.value() = {left, right};
        intervals_.insert(last, std::move(merged));
        return added;
    }

    /**
     * @brief 整数 x を追加する。
     * @param x 追加する整数。
     * @return 追加できた場合は 1、すでに含まれていた場合は 0。
     * @throws std::out_of_range x が T の最大値の場合。
     */
    length_type insert(T x) {
        if (x == std::numeric_limits<T>::max()) {
            throw std::out_of_range("IntervalSet の右端を座標型で表せません");
        }
        return insert(x, static_cast<T>(x + 1));
    }

    /**
     * @brief 半開区間 [left, right) に含まれる整数を集合から取り除く。
     * @param left 区間の左端。
     * @param right 区間の右端。
     * @pre left <= right
     * @return 集合から取り除かれた整数の個数。
     */
    length_type erase(T left, T right) {
        assert(left <= right);
        if (left >= right) return 0;

        auto first = intervals_.lower_bound({left, std::numeric_limits<T>::lowest()});
        if (first != begin() && left < std::prev(first)->second) --first;

        auto last = first;
        T last_right = right;
        length_type removed = 0;
        while (last != end() && last->first < right) {
            last_right = last->second;
            removed += length(std::max(left, last->first), std::min(right, last_right));
            ++last;
        }
        if (first == last) return 0;

        // 右に残る区間を先に確保し、割り当てに失敗しても元の区間を保つ。
        if (right < last_right) last = intervals_.emplace_hint(last, right, last_right);
        if (first->first < left) {
            const auto remaining = std::next(first);
            auto prefix = intervals_.extract(first);
            prefix.value().second = left;
            intervals_.insert(remaining, std::move(prefix));
            first = remaining;
        }
        intervals_.erase(first, last);
        return removed;
    }

    /**
     * @brief 整数 x を集合から取り除く。
     * @param x 取り除く整数。
     * @return 取り除いた場合は 1、含まれていなかった場合は 0。
     */
    length_type erase(T x) {
        if (x == std::numeric_limits<T>::max()) return 0;
        return erase(x, static_cast<T>(x + 1));
    }

    /**
     * @brief 整数 x が集合に含まれるか判定する。
     * @param x 判定する整数。
     * @return x が含まれる場合は true。
     */
    bool contains(T x) const { return find(x) != end(); }

    /**
     * @brief 半開区間 [left, right) のすべての整数が集合に含まれるか判定する。
     * @param left 区間の左端。
     * @param right 区間の右端。
     * @pre left <= right
     * @return 区間全体が含まれる場合、または空区間の場合は true。
     */
    bool contains(T left, T right) const {
        assert(left <= right);
        if (left == right) return true;
        const auto it = find(left);
        return it != end() && right <= it->second;
    }

    /**
     * @brief 整数 x を含む最大区間を探す。
     * @param x 探す整数。
     * @return 該当する区間のイテレータ。存在しない場合は end()。
     */
    const_iterator find(T x) const {
        auto it = intervals_.upper_bound({x, std::numeric_limits<T>::max()});
        if (it == begin()) return end();
        --it;
        return x < it->second ? it : end();
    }

    /**
     * @brief x 以上で集合に含まれない最小の整数を求める。
     * @param x 探索の下限。
     * @return x が含まれる場合は該当区間の右端、そうでなければ x。
     */
    T mex(T x = 0) const {
        const auto it = find(x);
        return it == end() ? x : it->second;
    }

    /**
     * @brief 最も左にある区間を指すイテレータを返す。
     * @return 空集合の場合は end()。
     */
    const_iterator begin() const { return intervals_.begin(); }

    /** @brief 区間列の終端イテレータを返す。 */
    const_iterator end() const { return intervals_.end(); }

    /** @brief 保持している区間の個数を返す。 */
    usize size() const { return intervals_.size(); }

    /** @brief 集合が空の場合に true を返す。 */
    bool empty() const { return intervals_.empty(); }

private:
    static length_type length(T left, T right) {
        const auto unsigned_left = static_cast<length_type>(left);
        const auto unsigned_right = static_cast<length_type>(right);
        return static_cast<length_type>(unsigned_right - unsigned_left);
    }

    Set intervals_;
};

}  // namespace gwen
