#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <map>
#include <utility>
#include <vector>

#include "gwen/types.hpp"

namespace gwen {

/**
 * @brief 辺の追加・削除を含む無向グラフの連結判定を一括処理する
 * @details 操作を時系列順に登録し、solve() で連結判定の結果をまとめて取得する。
 */
class OfflineDynamicConnectivity {
private:
    using Edge = std::pair<i32, i32>;

    enum class OperationKind
    {
        add,
        remove,
        query
    };

    struct Operation {
        OperationKind kind;
        Edge edge;
    };

    struct ActiveEdge {
        usize start;
        usize count;
    };

    class RollbackDsu {
    private:
        struct Merge {
            i32 child;
            i32 child_size;
        };

        std::vector<i32> parent_or_size_;
        std::vector<Merge> history_;

    public:
        explicit RollbackDsu(i32 n) : parent_or_size_(static_cast<usize>(n), -1) {}

        i32 leader(i32 v) const {
            while (parent_or_size_[v] >= 0) v = parent_or_size_[v];
            return v;
        }

        usize snapshot() const { return history_.size(); }

        void merge(i32 u, i32 v) {
            u = leader(u);
            v = leader(v);
            if (u == v) return;
            if (parent_or_size_[u] > parent_or_size_[v]) std::swap(u, v);
            history_.push_back({v, parent_or_size_[v]});
            parent_or_size_[u] += parent_or_size_[v];
            parent_or_size_[v] = u;
        }

        void rollback(usize snapshot) {
            while (history_.size() > snapshot) {
                const auto [child, child_size] = history_.back();
                parent_or_size_[parent_or_size_[child]] -= child_size;
                parent_or_size_[child] = child_size;
                history_.pop_back();
            }
        }
    };

    i32 n_;
    std::vector<Operation> operations_;

    void record(OperationKind kind, i32 u, i32 v) {
        assert(0 <= u && u < n_);
        assert(0 <= v && v < n_);
        if (u > v) std::swap(u, v);
        operations_.push_back({kind, {u, v}});
    }

public:
    /**
     * @brief 辺のない無向グラフを作る
     * @param n 頂点数。0 以上。
     */
    explicit OfflineDynamicConnectivity(i32 n) : n_(n) { assert(n >= 0); }

    /**
     * @brief 頂点 u と v を結ぶ辺を 1 本追加する操作を登録する
     * @param u 辺の一方の端点
     * @param v 辺のもう一方の端点
     */
    void add_edge(i32 u, i32 v) { record(OperationKind::add, u, v); }

    /**
     * @brief 頂点 u と v を結ぶ辺を 1 本削除する操作を登録する
     * @param u 辺の一方の端点
     * @param v 辺のもう一方の端点
     * @pre この操作の直前に両端点を結ぶ辺が 1 本以上存在する。
     */
    void remove_edge(i32 u, i32 v) { record(OperationKind::remove, u, v); }

    /**
     * @brief この時点で頂点 u と v が連結かを判定する操作を登録する
     * @param u 判定する一方の頂点
     * @param v 判定するもう一方の頂点
     */
    void query_same(i32 u, i32 v) { record(OperationKind::query, u, v); }

    /**
     * @brief 登録済みの操作を処理する
     * @return 連結判定の結果を登録順に並べた配列
     */
    std::vector<bool> solve() const {
        const auto query_count =
            static_cast<usize>(std::ranges::count(operations_, OperationKind::query, &Operation::kind));
        const usize leaf_count = std::bit_ceil(std::max(usize{1}, query_count));
        std::vector<std::vector<Edge>> tree(2 * leaf_count);
        std::vector<Edge> queries;
        queries.reserve(query_count);

        // 辺が有効な判定番号の半開区間 [first, last) を登録する。
        auto add_interval = [&](usize first, usize last, Edge edge) {
            for (first += leaf_count, last += leaf_count; first < last; first /= 2, last /= 2) {
                if (first % 2 == 1) tree[first++].push_back(edge);
                if (last % 2 == 1) tree[--last].push_back(edge);
            }
        };

        {
            std::map<Edge, ActiveEdge> active;
            for (const auto& [kind, edge] : operations_) {
                switch (kind) {
                    case OperationKind::add:
                        ++active.try_emplace(edge, ActiveEdge{queries.size(), 0}).first->second.count;
                        break;
                    case OperationKind::remove: {
                        auto it = active.find(edge);
                        assert(it != active.end());
                        if (--it->second.count == 0) {
                            add_interval(it->second.start, queries.size(), edge);
                            active.erase(it);
                        }
                        break;
                    }
                    case OperationKind::query:
                        queries.push_back(edge);
                        break;
                }
            }
            for (const auto& [edge, interval] : active) add_interval(interval.start, query_count, edge);
        }

        std::vector<bool> answers(query_count);
        if (query_count == 0) return answers;

        RollbackDsu dsu(n_);
        auto visit = [&](this auto&& self, usize node) -> void {
            const usize snapshot = dsu.snapshot();
            for (const auto& [u, v] : tree[node]) dsu.merge(u, v);
            if (node < leaf_count) {
                self(2 * node);
                self(2 * node + 1);
            }
            else {
                const usize index = node - leaf_count;
                if (index < query_count) {
                    const auto [u, v] = queries[index];
                    answers[index] = dsu.leader(u) == dsu.leader(v);
                }
            }
            dsu.rollback(snapshot);
        };
        visit(1);
        return answers;
    }
};

}  // namespace gwen
