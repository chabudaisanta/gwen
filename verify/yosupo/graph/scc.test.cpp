#define PROBLEM "https://judge.yosupo.jp/problem/scc"

// clang-format off
#include "gwen/graph/scc.hpp"
// clang-format on

#include <iostream>

using namespace gwen;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    i32 n, m;
    std::cin >> n >> m;
    DirectedGraph<i32> g(n);
    for (i32 i = 0; i < m; ++i) {
        i32 u, v;
        std::cin >> u >> v;
        g.add_edge(u, v);
    }
    g.build();

    const StronglyConnectedComponents scc(g);
    std::cout << scc.components().size() << '\n';
    for (const auto& component : scc.components()) {
        std::cout << component.size();
        for (i32 vertex : component) std::cout << ' ' << vertex;
        std::cout << '\n';
    }
}
