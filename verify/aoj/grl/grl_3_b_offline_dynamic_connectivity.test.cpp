#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_B"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "gwen/graph/offline_dynamic_connectivity.hpp"
#include "gwen/types.hpp"

using namespace gwen;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    i32 n, m;
    std::cin >> n >> m;
    OfflineDynamicConnectivity dc(n);
    std::vector<std::pair<i32, i32>> edges(m);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        if (u > v) std::swap(u, v);
        dc.add_edge(u, v);
    }

    // 1 本だけ外したときに端点が非連結になる辺が橋。
    std::sort(edges.begin(), edges.end());
    for (const auto& [u, v] : edges) {
        dc.remove_edge(u, v);
        dc.query_same(u, v);
        dc.add_edge(u, v);
    }
    const auto answers = dc.solve();
    for (usize i = 0; i < edges.size(); ++i) {
        if (!answers[i]) std::cout << edges[i].first << ' ' << edges[i].second << '\n';
    }
}
