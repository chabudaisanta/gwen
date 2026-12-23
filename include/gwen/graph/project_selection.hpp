#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <type_traits>
#include <vector>

#include "gwen/graph/max_flow.hpp"
#include "gwen/types.hpp"

namespace gwen {

/**
 * @brief 二値変数の費用最小化を最小カットに帰着します。
 * @tparam Cost 費用と容量を表す符号付き整数型
 * @tparam MaxFlow 最大流の実装
 */
template <std::signed_integral Cost, class MaxFlow = Dinic<Cost>>
    requires std::same_as<Cost, std::remove_cv_t<Cost>>
class ProjectSelection {
    struct Edge {
        i32 from;
        i32 to;
        Cost capacity;
    };

    i32 variables;
    i32 vertices;
    Cost offset = 0;
    Cost soft_capacity = 0;
    std::vector<Edge> soft;
    std::vector<Edge> hard;
    static constexpr i32 source = 0;
    static constexpr i32 sink = 1;

    static i32 initial_vertices(i32 n) {
        assert(0 <= n && n <= std::numeric_limits<i32>::max() - 2);
        return n + 2;
    }

    i32 vertex(i32 variable) const {
        assert(0 <= variable && variable < variables);
        return variable + 2;
    }

    i32 auxiliary() {
        assert(vertices < std::numeric_limits<i32>::max());
        return vertices++;
    }

    void add_soft(i32 from, i32 to, Cost capacity) {
        assert(capacity >= 0);
        if (from == to || capacity == 0) return;
        assert(capacity <= std::numeric_limits<Cost>::max() - soft_capacity);
        soft_capacity += capacity;
        soft.push_back({from, to, capacity});
    }

    void add_vertex_cost(i32 v, Cost cost_zero, Cost cost_one) {
        const Cost base = std::min(cost_zero, cost_one);
        offset += base;
        add_soft(source, v, cost_zero - base);
        add_soft(v, sink, cost_one - base);
    }

public:
    /** @brief 最小費用と、各変数の最適な値を表します。 */
    struct Result {
        Cost cost;
        std::vector<bool> values;
    };

    /** @brief 二値変数 @p n 個からなる問題を作ります。 */
    explicit ProjectSelection(i32 n) : variables(n), vertices(initial_vertices(n)) {}

    /** @brief 変数 @p i の値が 0 または 1 のときの費用を加えます。 */
    void add_unary_cost(i32 i, Cost cost_zero, Cost cost_one) { add_vertex_cost(vertex(i), cost_zero, cost_one); }

    /**
     * @brief 変数 @p i と @p j の値の組に応じた費用を加えます。
     * @pre 異なる変数では cost[0][0] + cost[1][1] <= cost[0][1] + cost[1][0]。
     */
    void add_pairwise_cost(i32 i, i32 j, const std::array<std::array<Cost, 2>, 2>& cost) {
        const i32 from = vertex(i);
        const i32 to = vertex(j);
        if (i == j) {
            add_vertex_cost(from, cost[0][0], cost[1][1]);
            return;
        }
        const Cost first = cost[1][1] - cost[0][1];
        const Cost second = cost[0][1] - cost[0][0];
        const Cost capacity = (cost[1][0] - cost[0][0]) - first;
        assert(capacity >= 0);
        offset += cost[0][0];
        add_vertex_cost(from, 0, first);
        add_vertex_cost(to, 0, second);
        add_soft(from, to, capacity);
    }

    /** @brief グループ内に値 @p value の変数が一つでもあれば損失を加えます。 */
    void add_any_penalty(std::span<const i32> group, bool value, Cost penalty) {
        assert(penalty >= 0);
        if (group.empty() || penalty == 0) return;
        const i32 aux = auxiliary();
        if (value) {
            add_soft(aux, sink, penalty);
            for (i32 i : group) hard.push_back({vertex(i), aux, 0});
        }
        else {
            add_soft(source, aux, penalty);
            for (i32 i : group) hard.push_back({aux, vertex(i), 0});
        }
    }

    /** @brief グループ内の全変数が値 @p value なら報酬を費用から引きます。 */
    void add_all_reward(std::span<const i32> group, bool value, Cost reward) {
        assert(reward >= 0);
        offset -= reward;
        add_any_penalty(group, !value, reward);
    }

    /** @brief 変数 @p from が 1 なら変数 @p to も 1 となるように制約します。 */
    void add_implication(i32 from, i32 to) {
        const i32 u = vertex(from);
        const i32 v = vertex(to);
        if (u != v) hard.push_back({u, v, 0});
    }

    /** @brief 変数 @p i の値を @p value に固定します。 */
    void fix(i32 i, bool value) {
        const i32 v = vertex(i);
        hard.push_back(value ? Edge{source, v, 0} : Edge{v, sink, 0});
    }

    /**
     * @brief 最小費用と最適な割り当てを求めます。
     * @return 強制条件を満たす割り当てがなければ std::nullopt
     */
    std::optional<Result> solve() const {
        if (!hard.empty()) {
            std::vector<std::vector<i32>> adjacency(vertices);
            for (const auto& edge : hard) adjacency[edge.from].push_back(edge.to);
            std::vector<bool> seen(vertices);
            std::queue<i32> pending;
            seen[source] = true;
            pending.push(source);
            while (!pending.empty()) {
                const i32 v = pending.front();
                pending.pop();
                for (i32 to : adjacency[v]) {
                    if (to == sink) return std::nullopt;
                    if (seen[to]) continue;
                    seen[to] = true;
                    pending.push(to);
                }
            }
        }

        const bool has_hard_edges = !hard.empty();
        assert(!has_hard_edges || vertices < std::numeric_limits<i32>::max());
        const i32 start = has_hard_edges ? vertices : source;
        MaxFlow flow(vertices + has_hard_edges);
        for (const auto& edge : soft) flow.add_edge(edge.from, edge.to, edge.capacity);
        if (has_hard_edges) {
            assert(soft_capacity < std::numeric_limits<Cost>::max());
            const Cost infinite = soft_capacity + 1;
            for (const auto& edge : hard) flow.add_edge(edge.from, edge.to, infinite);
            // 強制辺を使わないカットはこの容量未満なので、この辺は最小カットに含まれない。
            // 新しい始点の出容量を抑え、Push–Relabel 法でも超過流を Cost に収める。
            flow.add_edge(start, source, infinite);
        }
        const Cost cut = flow.max_flow(start, sink);
        const auto reachable = flow.min_cut(start);
        return Result{static_cast<Cost>(offset + cut),
                      std::vector<bool>(reachable.begin() + 2, reachable.begin() + 2 + variables)};
    }
};

}  // namespace gwen
