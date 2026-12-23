#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <limits>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

#include "gwen/types.hpp"

namespace gwen {
namespace internal {

template <std::integral Cap>
    requires(!std::same_as<Cap, bool>)
class FlowNetwork {
protected:
    struct Arc {
        i32 to;
        i32 reverse;
        Cap capacity;
    };

    std::vector<std::vector<Arc>> graph;
    std::vector<std::pair<i32, i32>> positions;

    static usize checked_size(i32 n) {
        assert(n >= 0);
        return n;
    }

    void check_vertex(i32 v) const { assert(v >= 0 && static_cast<usize>(v) < graph.size()); }

    void push(i32 from, i32 index, Cap amount) {
        auto& arc = graph[from][index];
        arc.capacity -= amount;
        graph[arc.to][arc.reverse].capacity += amount;
    }

public:
    /** @brief 元の辺の端点・容量・現在の流量を表します。 */
    struct Edge {
        i32 from;
        i32 to;
        Cap capacity;
        Cap flow;
    };

    /** @brief 頂点数 @p n の空グラフを作ります。 */
    explicit FlowNetwork(i32 n) : graph(checked_size(n)) {}

    /**
     * @brief 容量 @p capacity の有向辺を追加します。
     * @return 追加した辺の ID
     */
    i32 add_edge(i32 from, i32 to, Cap capacity) {
        check_vertex(from);
        check_vertex(to);
        assert(capacity >= 0);
        const i32 index = static_cast<i32>(graph[from].size());
        const i32 reverse = static_cast<i32>(graph[to].size()) + (from == to);
        const i32 id = static_cast<i32>(positions.size());
        positions.emplace_back(from, index);
        graph[from].push_back({to, reverse, capacity});
        graph[to].push_back({from, index, 0});
        return id;
    }

    /** @brief ID @p id の辺の端点・容量・流量を返します。 */
    Edge get_edge(i32 id) const {
        assert(id >= 0 && static_cast<usize>(id) < positions.size());
        const auto [from, index] = positions[id];
        const auto& arc = graph[from][index];
        const Cap flow = graph[arc.to][arc.reverse].capacity;
        return {from, arc.to, static_cast<Cap>(arc.capacity + flow), flow};
    }

    /** @brief 残余グラフで @p source から到達できる頂点を返します。 */
    std::vector<bool> min_cut(i32 source) const {
        check_vertex(source);
        std::vector<bool> reachable(graph.size());
        std::queue<i32> pending;
        reachable[source] = true;
        pending.push(source);
        while (!pending.empty()) {
            const i32 v = pending.front();
            pending.pop();
            for (const auto& arc : graph[v]) {
                if (arc.capacity == 0 || reachable[arc.to]) continue;
                reachable[arc.to] = true;
                pending.push(arc.to);
            }
        }
        return reachable;
    }
};

}  // namespace internal

/**
 * @brief Dinic 法による最大流です。
 * @tparam Cap 容量と流量を表す整数型
 */
template <std::integral Cap>
    requires(!std::same_as<Cap, bool>)
class Dinic : public internal::FlowNetwork<Cap> {
    using Base = internal::FlowNetwork<Cap>;

public:
    /** @brief 頂点数 @p n の空グラフを作ります。 */
    explicit Dinic(i32 n) : Base(n) {}

    /**
     * @brief 残余グラフで追加できる最大流量を返し、流量を更新します。
     * @pre 端点は範囲内で互いに異なり、再実行時は同じ端点対を指定します。
     */
    Cap max_flow(i32 source, i32 sink) {
        this->check_vertex(source);
        this->check_vertex(sink);
        assert(source != sink);
        auto& graph = this->graph;
        std::vector<i32> level(graph.size());
        std::vector<i32> current(graph.size());
        std::vector<i32> path;
        std::vector<Cap> bottleneck;
        Cap total = 0;
        while (true) {
            std::fill(level.begin(), level.end(), -1);
            std::queue<i32> pending;
            level[source] = 0;
            pending.push(source);
            while (level[sink] < 0 && !pending.empty()) {
                const i32 v = pending.front();
                pending.pop();
                for (const auto& arc : graph[v]) {
                    if (arc.capacity == 0 || level[arc.to] >= 0) continue;
                    level[arc.to] = level[v] + 1;
                    pending.push(arc.to);
                }
            }
            if (level[sink] < 0) return total;

            std::fill(current.begin(), current.end(), 0);
            path.assign(1, source);
            bottleneck.assign(1, std::numeric_limits<Cap>::max());
            while (!path.empty()) {
                const i32 v = path.back();
                if (v == sink) {
                    const Cap amount = bottleneck.back();
                    assert(amount <= std::numeric_limits<Cap>::max() - total);
                    total += amount;
                    for (usize i = 0; i + 1 < path.size(); ++i) {
                        const i32 from = path[i];
                        this->push(from, current[from], amount);
                    }
                    path.resize(1);
                    bottleneck.resize(1);
                    continue;
                }

                auto& index = current[v];
                while (static_cast<usize>(index) < graph[v].size()) {
                    const auto& arc = graph[v][index];
                    if (arc.capacity > 0 && level[arc.to] == level[v] + 1) break;
                    ++index;
                }
                if (static_cast<usize>(index) == graph[v].size()) {
                    level[v] = -1;
                    path.pop_back();
                    bottleneck.pop_back();
                }
                else {
                    const auto& arc = graph[v][index];
                    path.push_back(arc.to);
                    const Cap limit = std::min(bottleneck.back(), arc.capacity);
                    bottleneck.push_back(limit);
                }
            }
        }
    }
};

/**
 * @brief FIFO Push–Relabel 法による最大流です。
 * @tparam Cap 容量と流量を表す整数型
 */
template <std::integral Cap>
    requires(!std::same_as<Cap, bool>)
class PushRelabel : public internal::FlowNetwork<Cap> {
    using Base = internal::FlowNetwork<Cap>;

public:
    /** @brief 頂点数 @p n の空グラフを作ります。 */
    explicit PushRelabel(i32 n) : Base(n) {}

    /**
     * @brief 残余グラフで追加できる最大流量を返し、流量を更新します。
     * @pre 端点は範囲内で互いに異なり、再実行時は同じ端点対を指定します。
     * @pre 始点の出残余容量の合計は Cap に収まります。自己ループは除きます。
     */
    Cap max_flow(i32 source, i32 sink) {
        this->check_vertex(source);
        this->check_vertex(sink);
        assert(source != sink);
        auto& graph = this->graph;
        std::vector<i64> height(graph.size());
        std::vector<i32> current(graph.size());
        std::vector<Cap> excess(graph.size());
        std::queue<i32> active;
        height[source] = static_cast<i64>(graph.size());

        auto send = [&](i32 from, i32 index, Cap amount) {
            const i32 to = graph[from][index].to;
            this->push(from, index, amount);
            if (to == source) return;
            if (to != sink && excess[to] == 0) active.push(to);
            excess[to] += amount;
        };

        [[maybe_unused]] Cap source_capacity = 0;
        for (usize i = 0; i < graph[source].size(); ++i) {
            const auto& arc = graph[source][i];
            if (arc.to == source || arc.capacity == 0) continue;
            assert(arc.capacity <= std::numeric_limits<Cap>::max() - source_capacity);
            source_capacity += arc.capacity;
            send(source, static_cast<i32>(i), arc.capacity);
        }

        while (!active.empty()) {
            const i32 v = active.front();
            active.pop();
            while (excess[v] > 0) {
                auto& index = current[v];
                if (static_cast<usize>(index) == graph[v].size()) {
                    i64 lowest = std::numeric_limits<i64>::max();
                    for (const auto& arc : graph[v]) {
                        if (arc.to != v && arc.capacity > 0) {
                            lowest = std::min(lowest, height[arc.to]);
                        }
                    }
                    assert(lowest < std::numeric_limits<i64>::max());
                    height[v] = lowest + 1;
                    index = 0;
                    continue;
                }
                const auto& arc = graph[v][index];
                if (arc.capacity > 0 && height[v] == height[arc.to] + 1) {
                    const Cap amount = std::min(excess[v], arc.capacity);
                    excess[v] -= amount;
                    send(v, index, amount);
                }
                else {
                    ++index;
                }
            }
        }
        return excess[sink];
    }
};

}  // namespace gwen
