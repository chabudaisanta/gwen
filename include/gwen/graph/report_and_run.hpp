#pragma once

#include <algorithm>
#include <cassert>
#include <compare>
#include <concepts>
#include <limits>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

#include "gwen/graph/bellman_ford.hpp"
#include "gwen/graph/graph.hpp"
#include "gwen/types.hpp"

namespace gwen {

namespace internal {

struct ReportAndRunOutgoingEdge {
    usize to;
    i128 weight;
};

struct ReportAndRunIncomingEdge {
    usize from;
    usize next = 0;
};

struct ReportAndRunAdjacency {
    std::vector<std::vector<ReportAndRunOutgoingEdge>> outgoing;
    std::vector<std::vector<ReportAndRunIncomingEdge>> incoming;

    explicit ReportAndRunAdjacency(usize n) : outgoing(n), incoming(n) {}

    void add_edge(usize from, usize to, i128 weight) {
        outgoing[from].push_back({to, weight});
        incoming[to].push_back({from});
    }
};

inline ReportAndRunAdjacency report_and_run_reduce_degrees(usize reduced_size,
                                                           const std::vector<BellmanFordEdge>& edges,
                                                           std::vector<usize> out_degree,
                                                           std::vector<usize> in_degree) {
    const usize n = out_degree.size();
    ReportAndRunAdjacency graph(reduced_size);
    std::vector<usize> out_slot(n), in_slot(n);
    std::iota(out_slot.begin(), out_slot.end(), usize{0});
    std::iota(in_slot.begin(), in_slot.end(), usize{0});
    usize next_vertex = n;

    for (const auto& e : edges) {
        const usize from = out_slot[e.u];
        const usize to = in_slot[e.v];
        graph.add_edge(from, to, e.w);

        // 現在の頂点に元の辺を 1 本置き、残りが 2 本以上なら重み 0 の辺で鎖を伸ばす。
        if (out_degree[e.u]-- > 2) {
            out_slot[e.u] = next_vertex++;
            graph.add_edge(from, out_slot[e.u], 0);
        }
        if (in_degree[e.v]-- > 2) {
            in_slot[e.v] = next_vertex++;
            graph.add_edge(in_slot[e.v], to, 0);
        }
    }
    assert(next_vertex == reduced_size);
    return graph;
}

struct ReportAndRunDistance {
    i128 weight = bellman_ford_inf;
    usize hops = 0;

    auto operator<=>(const ReportAndRunDistance&) const = default;
};

struct ReportAndRunCandidate {
    i128 weight;
    usize hops;
    usize vertex;

    auto operator<=>(const ReportAndRunCandidate&) const = default;
};

template <std::signed_integral T, typename DistanceAt>
std::vector<std::vector<T>> report_and_run_restore(const std::vector<i128>& potential, DistanceAt distance_at) {
    const usize n = potential.size();
    constexpr T inf = std::numeric_limits<T>::max();
    std::vector<std::vector<T>> result(n, std::vector<T>(n, inf));
    for (usize u = 0; u < n; ++u) {
        for (usize v = 0; v < n; ++v) {
            const i128 reweighted = distance_at(u, v);
            if (reweighted == bellman_ford_inf) continue;
            const i128 distance = reweighted - potential[u] + potential[v];
            assert(std::numeric_limits<T>::min() <= distance && distance < inf);
            result[u][v] = static_cast<T>(distance);
        }
    }
    return result;
}

template <std::signed_integral T>
std::vector<std::vector<T>> report_and_run_dense(const std::vector<BellmanFordEdge>& edges,
                                                 const std::vector<i128>& potential) {
    const usize n = potential.size();
    std::vector<std::vector<i128>> dist(n, std::vector<i128>(n, bellman_ford_inf));
    for (usize u = 0; u < n; ++u) dist[u][u] = 0;
    for (const auto& e : edges) dist[e.u][e.v] = std::min(dist[e.u][e.v], e.w);

    for (usize k = 0; k < n; ++k) {
        for (auto& row : dist) {
            const i128 to_k = row[k];
            if (to_k == bellman_ford_inf) continue;
            for (usize v = 0; v < n; ++v) {
                if (dist[k][v] != bellman_ford_inf) row[v] = std::min(row[v], to_k + dist[k][v]);
            }
        }
    }
    return report_and_run_restore<T>(potential, [&](usize u, usize v) { return dist[u][v]; });
}

template <std::signed_integral T>
std::vector<std::vector<T>> report_and_run_bounded(ReportAndRunAdjacency graph, const std::vector<i128>& potential) {
    const usize n = graph.outgoing.size();
    std::vector<std::vector<ReportAndRunDistance>> dist(n, std::vector<ReportAndRunDistance>(n));
    std::vector<std::vector<bool>> settled(n, std::vector<bool>(n));
    std::vector<std::vector<usize>> order(n);
    std::vector<std::vector<ReportAndRunCandidate>> candidates(n);
    std::vector<usize> pending;

    const auto settle = [&](usize source, usize vertex) {
        settled[source][vertex] = true;
        order[source].push_back(vertex);
        const auto [weight, hops] = dist[source][vertex];
        for (const auto& e : graph.outgoing[vertex]) {
            auto& to = dist[source][e.to];
            to = std::min(to, ReportAndRunDistance{weight + e.weight, hops + 1});
        }

        auto& stack = candidates[source];
        while (!stack.empty() && settled[source][stack.back().vertex]) stack.pop_back();
    };

    const auto offer = [&](usize source, usize vertex) {
        assert(!settled[source][vertex]);
        const auto [weight, hops] = dist[source][vertex];
        if (weight == bellman_ford_inf) return;
        const ReportAndRunCandidate key{weight, hops, vertex};
        auto& stack = candidates[source];
        if (stack.empty() || key < stack.back()) {
            // 追加時点のキーを保存し、候補が改善した始点を通知する。
            stack.push_back(key);
            pending.push_back(source);
        }
    };

    for (usize source = 0; source < n; ++source) {
        dist[source][source] = {0, 0};
        settle(source, source);
    }

    for (usize round = 1; round < n; ++round) {
        // Report の間は距離と確定順を固定し、入辺を通じて改善候補を伝播させる。
        pending.resize(n);
        std::iota(pending.begin(), pending.end(), usize{0});
        while (!pending.empty()) {
            const usize u = pending.back();
            pending.pop_back();
            for (auto& e : graph.incoming[u]) {
                while (e.next < order[u].size() && settled[e.from][order[u][e.next]]) ++e.next;
                if (e.next < order[u].size()) {
                    offer(e.from, order[u][e.next]);
                }
                else if (!candidates[u].empty()) {
                    offer(e.from, candidates[u].back().vertex);
                }
            }
        }

        // Run では各始点から次の 1 頂点を確定する。
        bool advanced = false;
        for (usize source = 0; source < n; ++source) {
            if (candidates[source].empty()) continue;
            settle(source, candidates[source].back().vertex);
            advanced = true;
        }
        if (!advanced) break;
    }

    return report_and_run_restore<T>(potential, [&](usize u, usize v) { return dist[u][v].weight; });
}

}  // namespace internal

/**
 * @brief Report-and-Run 法で全点対最短距離を求める。
 * @tparam G 64 ビット以下の符号付き整数を重みとするグラフ型。
 * @param g 構築済みグラフ。
 * @return 最短距離の行列。到達不能は重み型の最大値、負閉路があれば std::nullopt。
 * @pre 有限の最短距離は重み型の最小値以上かつ最大値未満であること。
 * @details 時間・空間計算量は O((N + M)^2)。v1 の第 2 節と第 4.1 節に基づく。
 * @see https://arxiv.org/abs/2612.03886
 */
template <graph G>
    requires std::signed_integral<typename G::weight_type> && (sizeof(typename G::weight_type) <= sizeof(i64))
std::optional<std::vector<std::vector<typename G::weight_type>>> report_and_run(const G& g) {
    using T = typename G::weight_type;
    const i32 n = g.size();
    auto edges = internal::bellman_ford_edges(g);
    std::vector<i128> potential(n, 0);
    if (std::ranges::any_of(edges, [](const auto& e) { return e.w < 0; })) {
        // 全頂点への重み 0 の辺を持つ仮想始点から Bellman–Ford 法を実行する。
        auto state = internal::bellman_ford_relax(n, edges, std::move(potential), n);
        if (std::ranges::any_of(state.updated, [](bool updated) { return updated; })) return std::nullopt;
        potential = std::move(state.dist);
        for (auto& e : edges) e.w += potential[e.u] - potential[e.v];
    }

    std::vector<usize> out_degree(n), in_degree(n);
    for (const auto& e : edges) {
        ++out_degree[e.u];
        ++in_degree[e.v];
    }
    usize reduced_size = n;
    for (i32 u = 0; u < n; ++u) {
        if (out_degree[u] > 2) reduced_size += out_degree[u] - 2;
        if (in_degree[u] > 2) reduced_size += in_degree[u] - 2;
    }

    // 次数削減後の頂点数 K に対し K^2 >= N^3 なら、元の頂点数で Floyd–Warshall 法を使う。
    if (static_cast<u128>(reduced_size) * reduced_size >= static_cast<u128>(n) * n * n) {
        return internal::report_and_run_dense<T>(edges, potential);
    }
    return internal::report_and_run_bounded<T>(
        internal::report_and_run_reduce_degrees(reduced_size, edges, std::move(out_degree), std::move(in_degree)),
        potential);
}

}  // namespace gwen
