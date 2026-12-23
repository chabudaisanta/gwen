#pragma once

#include <cassert>
#include <span>
#include <vector>

#include "gwen/graph/graph.hpp"
#include "gwen/types.hpp"

namespace gwen {

/**
 * @brief 有向グラフの強連結成分と縮約 DAG を求める
 * @tparam EdgeType 辺の型
 */
template <edge EdgeType> class StronglyConnectedComponents {
    std::vector<i32> ids_;
    std::vector<std::vector<i32>> components_;
    DirectedGraph<i32> condensation_;

public:
    /**
     * @brief Kosaraju 法で強連結成分をトポロジカル順に番号付けする
     * @param g 構築済みの有向グラフ
     */
    explicit StronglyConnectedComponents(const GraphBase<EdgeType, true>& g) : ids_(g.size(), -1) {
        struct Frame {
            std::span<const EdgeType> edges;
            i32 vertex;
        };

        const i32 n = g.size();
        std::vector<bool> visited(n);
        std::vector<i32> finish_order;
        std::vector<Frame> dfs;
        for (i32 root = 0; root < n; ++root) {
            if (visited[root]) continue;
            visited[root] = true;
            dfs.push_back({g.edges(root), root});
            while (!dfs.empty()) {
                auto& frame = dfs.back();
                if (frame.edges.empty()) {
                    finish_order.push_back(frame.vertex);
                    dfs.pop_back();
                    continue;
                }
                const i32 v = frame.edges.front().v;
                frame.edges = frame.edges.subspan(1);
                if (visited[v]) continue;
                visited[v] = true;
                dfs.push_back({g.edges(v), v});
            }
        }

        DirectedGraph<i32> reversed(n);
        for (const auto& e : g.all_edges()) reversed.add_edge(e.v, e.u);
        reversed.build();

        std::vector<i32> pending;
        for (auto it = finish_order.rbegin(); it != finish_order.rend(); ++it) {
            const i32 root = *it;
            if (ids_[root] != -1) continue;
            const i32 id = static_cast<i32>(components_.size());
            auto& component = components_.emplace_back();
            ids_[root] = id;
            pending.push_back(root);
            while (!pending.empty()) {
                const i32 u = pending.back();
                pending.pop_back();
                component.push_back(u);
                for (i32 v : reversed.adjacent(u)) {
                    if (ids_[v] != -1) continue;
                    ids_[v] = id;
                    pending.push_back(v);
                }
            }
        }

        const i32 count = static_cast<i32>(components_.size());
        std::vector<i32> last_source(count, -1);
        condensation_ = DirectedGraph<i32>(count);
        for (i32 source = 0; source < count; ++source) {
            for (i32 u : components_[source]) {
                for (i32 v : g.adjacent(u)) {
                    const i32 target = ids_[v];
                    if (target == source || last_source[target] == source) continue;
                    last_source[target] = source;
                    condensation_.add_edge(source, target);
                }
            }
        }
        condensation_.build();
    }

    /**
     * @brief 頂点が属する成分の ID を返す
     * @param v 元のグラフの頂点
     * @return 0 始まりの成分 ID
     */
    i32 component_id(i32 v) const {
        assert(0 <= v && static_cast<usize>(v) < ids_.size());
        return ids_[v];
    }

    /**
     * @brief 成分 ID 順の頂点一覧を返す
     * @return 各成分に属する頂点の一覧への参照
     */
    const std::vector<std::vector<i32>>& components() const { return components_; }

    /**
     * @brief 成分を頂点とする縮約 DAG を返す
     * @return 構築済みの有向グラフへの参照。辺の重みはすべて 1
     */
    const DirectedGraph<i32>& condensation() const { return condensation_; }
};

}  // namespace gwen
