#pragma once

#include <algorithm>
#include <optional>
#include <span>
#include <vector>

#include "gwen/graph/graph.hpp"
#include "gwen/types.hpp"

namespace gwen {

/**
 * @brief 深さ優先探索で有向グラフをトポロジカルソートする
 * @tparam EdgeType 辺の型
 * @param g 構築済みの有向グラフ
 * @return 頂点のトポロジカル順序。閉路がある場合は std::nullopt
 */
template <edge EdgeType>
std::optional<std::vector<i32>> topological_sort(const GraphBase<EdgeType, true>& g) {
    enum class VisitState { unseen, active, finished };
    struct Frame {
        std::span<const EdgeType> edges;
        i32 vertex;
    };

    const i32 n = g.size();
    std::vector<VisitState> state(n, VisitState::unseen);
    std::vector<Frame> dfs;
    std::vector<i32> order;
    order.reserve(n);

    for (i32 root = 0; root < n; ++root) {
        if (state[root] != VisitState::unseen) continue;
        state[root] = VisitState::active;
        dfs.push_back({g.edges(root), root});
        while (!dfs.empty()) {
            auto& frame = dfs.back();
            if (frame.edges.empty()) {
                state[frame.vertex] = VisitState::finished;
                order.push_back(frame.vertex);
                dfs.pop_back();
                continue;
            }
            const i32 v = frame.edges.front().v;
            frame.edges = frame.edges.subspan(1);
            if (state[v] == VisitState::active) return std::nullopt;
            if (state[v] == VisitState::finished) continue;
            state[v] = VisitState::active;
            dfs.push_back({g.edges(v), v});
        }
    }

    std::ranges::reverse(order);
    return order;
}

}  // namespace gwen
