#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <limits>
#include <numeric>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

#include "gwen/graph/bellman_ford.hpp"
#include "gwen/graph/graph.hpp"
#include "gwen/types.hpp"

namespace gwen {

namespace internal {

constexpr i32 report_and_run_no_vertex = -1;

inline void report_and_run_merge_parallel_edges(i32 n, std::vector<BellmanFordEdge>& edges) {
    std::vector<i32> last_source(n, report_and_run_no_vertex);
    std::vector<usize> representative(n);
    usize count = 0;

    // bellman_ford_edges は始点順に辺を集めるため、終点ごとの代表を使い回せる。
    for (auto e : edges) {
        if (last_source[e.v] == e.u) {
            auto& weight = edges[representative[e.v]].w;
            weight = std::min(weight, e.w);
        }
        else {
            last_source[e.v] = e.u;
            representative[e.v] = count;
            edges[count++] = e;
        }
    }
    edges.resize(count);
}

struct ReportAndRunPath {
    i128 weight = bellman_ford_inf;
    i32 hops = 0;
    i32 predecessor = report_and_run_no_vertex;
    i32 first_hop = report_and_run_no_vertex;
    i32 next_recipient = report_and_run_no_vertex;
};

class ReportAndRunCandidates {
    struct Entry {
        i128 weight = 0;
        i32 hops = 0;
        i32 above = report_and_run_no_vertex;
        i32 below = report_and_run_no_vertex;
    };

    std::vector<Entry> entries_;
    i32 top_ = report_and_run_no_vertex;

    void remove(i32 vertex) {
        auto& entry = entries_[vertex];
        if (entry.above != report_and_run_no_vertex) {
            entries_[entry.above].below = entry.below;
        }
        else if (top_ == vertex) {
            top_ = entry.below;
        }
        else {
            return;
        }
        if (entry.below != report_and_run_no_vertex) entries_[entry.below].above = entry.above;
        entry.above = entry.below = report_and_run_no_vertex;
    }

public:
    explicit ReportAndRunCandidates(i32 n) : entries_(n) {}

    i32 top() const { return top_; }

    void pop() { remove(top_); }

    bool push_if_better(i32 vertex, const ReportAndRunPath& path) {
        if (top_ != report_and_run_no_vertex) {
            const auto& best = entries_[top_];
            if (std::tie(path.weight, path.hops, vertex) >= std::tie(best.weight, best.hops, top_)) return false;
        }

        // 緩和で暫定距離が変わっても、スタック上では追加時のキーを比較する。
        remove(vertex);
        entries_[vertex] = {path.weight, path.hops, report_and_run_no_vertex, top_};
        if (top_ != report_and_run_no_vertex) entries_[top_].above = vertex;
        top_ = vertex;
        return true;
    }
};

template <std::signed_integral T>
std::vector<std::vector<T>> report_and_run_pruned(const std::vector<BellmanFordEdge>& edges,
                                                  const std::vector<i128>& potential) {
    const i32 n = static_cast<i32>(potential.size());
    constexpr i32 none = report_and_run_no_vertex;
    std::vector<usize> outgoing_start(static_cast<usize>(n) + 1);
    for (const auto& e : edges) ++outgoing_start[e.u + 1];
    std::partial_sum(outgoing_start.begin(), outgoing_start.end(), outgoing_start.begin());
    std::vector<usize> next_in_order(edges.size());

    std::vector<std::vector<ReportAndRunPath>> path(n, std::vector<ReportAndRunPath>(n));
    std::vector<std::vector<bool>> settled(n, std::vector<bool>(n));
    std::vector<std::vector<i32>> order(n);
    std::vector<ReportAndRunCandidates> candidates;
    candidates.reserve(n);
    for (i32 source = 0; source < n; ++source) candidates.emplace_back(n);

    // recipients[x][u] は、x を確定し、その経路の最初の一歩が u である始点のリストの先頭。
    std::vector<std::vector<i32>> recipients(n, std::vector<i32>(n, none));
    std::vector<i32> pending;
    pending.reserve(n);
    std::vector<bool> queued(n);

    const auto settle = [&](i32 source, i32 vertex) {
        settled[source][vertex] = true;
        order[source].push_back(vertex);
        auto& prefix = path[source][vertex];
        if (source != vertex) {
            auto& head = recipients[vertex][prefix.first_hop];
            prefix.next_recipient = std::exchange(head, source);
        }

        for (usize i = outgoing_start[vertex]; i < outgoing_start[vertex + 1]; ++i) {
            const auto& e = edges[i];
            if (settled[source][e.v]) continue;
            auto& target = path[source][e.v];
            const i128 weight = prefix.weight + e.w;
            const i32 hops = prefix.hops + 1;
            if (std::tie(weight, hops, vertex) < std::tie(target.weight, target.hops, target.predecessor)) {
                target.weight = weight;
                target.hops = hops;
                target.predecessor = vertex;
                target.first_hop = source == vertex ? e.v : prefix.first_hop;
            }
        }
    };

    const auto offer = [&](i32 source, i32 vertex) {
        if (vertex == none || settled[source][vertex]) return;
        const auto& tentative = path[source][vertex];
        if (tentative.weight == bellman_ford_inf) return;
        if (candidates[source].push_if_better(vertex, tentative) && !queued[source]) {
            pending.push_back(source);
            queued[source] = true;
        }
    };

    for (i32 source = 0; source < n; ++source) {
        path[source][source].weight = 0;
        settle(source, source);
    }

    for (i32 round = 1; round < n; ++round) {
        // Initial Report では各辺について、隣接頂点から次の候補を受け取る。
        for (usize i = 0; i < edges.size(); ++i) {
            const auto& e = edges[i];
            const auto& neighbor_order = order[e.v];
            auto& next = next_in_order[i];
            while (next < neighbor_order.size() && settled[e.u][neighbor_order[next]]) ++next;
            const i32 vertex = next < neighbor_order.size() ? neighbor_order[next] : candidates[e.v].top();
            offer(e.u, vertex);
        }

        // Additional Report では、候補の最後の辺と経路の最初の一歩を使って通知先を絞る。
        while (!pending.empty()) {
            const i32 u = pending.back();
            pending.pop_back();
            queued[u] = false;
            const i32 target = candidates[u].top();
            assert(target != none);
            const i32 predecessor = path[u][target].predecessor;
            assert(predecessor != none);
            for (i32 source = recipients[predecessor][u]; source != none;
                 source = path[source][predecessor].next_recipient) {
                offer(source, target);
            }
        }

        bool advanced = false;
        for (i32 source = 0; source < n; ++source) {
            auto& stack = candidates[source];
            const i32 vertex = stack.top();
            if (vertex == none) continue;
            stack.pop();
            settle(source, vertex);
            advanced = true;
        }
        if (!advanced) break;
    }

    constexpr T inf = std::numeric_limits<T>::max();
    std::vector<std::vector<T>> result(n, std::vector<T>(n, inf));
    for (i32 u = 0; u < n; ++u) {
        for (i32 v = 0; v < n; ++v) {
            const i128 reweighted = path[u][v].weight;
            if (reweighted == bellman_ford_inf) continue;
            const i128 distance = reweighted - potential[u] + potential[v];
            assert(std::numeric_limits<T>::min() <= distance && distance < inf);
            result[u][v] = static_cast<T>(distance);
        }
    }
    return result;
}

}  // namespace internal

/**
 * @brief Pruned Report-and-Run 法で全点対最短距離を求める。
 * @tparam G 64 ビット以下の符号付き整数を重みとするグラフ型。
 * @param g 構築済みグラフ。
 * @return 最短距離の行列。到達不能は重み型の最大値、負閉路があれば std::nullopt。
 * @pre 有限の最短距離は重み型の最小値以上かつ最大値未満であること。
 * @details 時間 O(N(N + M))、空間 O(N^2 + M)。後続論文 v1 の第 4 節と系 8 に基づく。
 * @see https://arxiv.org/abs/2612.10885
 * @see https://arxiv.org/abs/2612.03886
 */
template <graph G>
    requires std::signed_integral<typename G::weight_type> && (sizeof(typename G::weight_type) <= sizeof(i64))
std::optional<std::vector<std::vector<typename G::weight_type>>> report_and_run(const G& g) {
    using T = typename G::weight_type;
    const i32 n = g.size();
    auto edges = internal::bellman_ford_edges(g);
    internal::report_and_run_merge_parallel_edges(n, edges);

    std::vector<i128> potential(n, 0);
    if (std::ranges::any_of(edges, [](const auto& e) { return e.w < 0; })) {
        auto state = internal::bellman_ford_relax(n, edges, std::move(potential), n);
        if (std::ranges::any_of(state.updated, [](bool updated) { return updated; })) return std::nullopt;
        potential = std::move(state.dist);
        for (auto& e : edges) e.w += potential[e.u] - potential[e.v];
    }
    std::erase_if(edges, [](const auto& e) { return e.u == e.v; });
    return internal::report_and_run_pruned<T>(edges, potential);
}

}  // namespace gwen
