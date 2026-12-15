#pragma once

#include <bit>
#include <cassert>
#include <concepts>
#include <vector>

#include "gwen/alge/abel.hpp"
#include "gwen/alge/monoid.hpp"
#include "gwen/types.hpp"

namespace gwen {
namespace internal {

template <bool Superset, typename T, typename Update>
void subset_transform(std::vector<T>& a, Update update) {
    const usize size = a.size();
    assert(std::has_single_bit(size));
    for (usize bit = 1; bit < size; bit <<= 1) {
        for (usize base = 0; base < size; base += 2 * bit) {
            for (usize offset = 0; offset < bit; ++offset) {
                const usize lower = base + offset;
                const usize upper = lower + bit;
                if constexpr (Superset) {
                    update(a[lower], a[upper]);
                } else {
                    update(a[upper], a[lower]);
                }
            }
        }
    }
}

template <monoid M>
typename M::S subset_transform_op(const typename M::S& lhs, const typename M::S& rhs) {
    using S = typename M::S;
    if constexpr (requires { { M::op(lhs, rhs) } -> std::convertible_to<S>; }) {
        return M::op(lhs, rhs);
    } else {
        return M::op(S(lhs), S(rhs));
    }
}

template <abel A>
typename A::S subset_transform_inv(const typename A::S& value) {
    using S = typename A::S;
    if constexpr (requires { { A::inv(value) } -> std::convertible_to<S>; }) {
        return A::inv(value);
    } else {
        return A::inv(S(value));
    }
}

}  // namespace internal

/**
 * @brief 部分集合の要素の和を求める
 * @tparam T 要素型
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。要素間の `+=` は加法演算として使えること。
 */
template <typename T>
void subset_zeta(std::vector<T>& a) {
    internal::subset_transform<false>(a, [](T& dest, const T& src) { dest += src; });
}

/**
 * @brief 部分集合の要素を集約する
 * @tparam M 可換モノイド
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。演算は可換モノイドの公理を満たすこと。演算が const 左辺値を受け取れない場合、要素をコピーできること。
 */
template <monoid M>
void subset_zeta_with(std::vector<typename M::S>& a) {
    internal::subset_transform<false>(a, [](auto&& dest, const typename M::S& src) {
        dest = internal::subset_transform_op<M>(dest, src);
    });
}

/**
 * @brief 部分集合ゼータ変換をメビウス変換で復元する
 * @tparam T 要素型
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。要素間の `-=` は加法の逆演算として使えること。
 */
template <typename T>
void subset_mobius(std::vector<T>& a) {
    internal::subset_transform<false>(a, [](T& dest, const T& src) { dest -= src; });
}

/**
 * @brief 部分集合ゼータ変換をメビウス変換で復元する
 * @tparam A アーベル群
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。演算はアーベル群の公理を満たすこと。op または inv が const 左辺値を受け取れない場合、要素をコピーできること。
 */
template <abel A>
void subset_mobius_with(std::vector<typename A::S>& a) {
    internal::subset_transform<false>(a, [](auto&& dest, const typename A::S& src) {
        dest = internal::subset_transform_op<A>(dest, internal::subset_transform_inv<A>(src));
    });
}

/**
 * @brief 上位集合の要素の和を求める
 * @tparam T 要素型
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。要素間の `+=` は加法演算として使えること。
 */
template <typename T>
void superset_zeta(std::vector<T>& a) {
    internal::subset_transform<true>(a, [](T& dest, const T& src) { dest += src; });
}

/**
 * @brief 上位集合の要素を集約する
 * @tparam M 可換モノイド
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。演算は可換モノイドの公理を満たすこと。演算が const 左辺値を受け取れない場合、要素をコピーできること。
 */
template <monoid M>
void superset_zeta_with(std::vector<typename M::S>& a) {
    internal::subset_transform<true>(a, [](auto&& dest, const typename M::S& src) {
        dest = internal::subset_transform_op<M>(dest, src);
    });
}

/**
 * @brief 上位集合ゼータ変換をメビウス変換で復元する
 * @tparam T 要素型
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。要素間の `-=` は加法の逆演算として使えること。
 */
template <typename T>
void superset_mobius(std::vector<T>& a) {
    internal::subset_transform<true>(a, [](T& dest, const T& src) { dest -= src; });
}

/**
 * @brief 上位集合ゼータ変換をメビウス変換で復元する
 * @tparam A アーベル群
 * @param a ビットマスクで添字付けした配列。変換結果で上書きする。
 * @pre a の長さは 2 の冪。演算はアーベル群の公理を満たすこと。op または inv が const 左辺値を受け取れない場合、要素をコピーできること。
 */
template <abel A>
void superset_mobius_with(std::vector<typename A::S>& a) {
    internal::subset_transform<true>(a, [](auto&& dest, const typename A::S& src) {
        dest = internal::subset_transform_op<A>(dest, internal::subset_transform_inv<A>(src));
    });
}

}  // namespace gwen
