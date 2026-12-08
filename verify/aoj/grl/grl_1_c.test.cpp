#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_C"

#include <iostream>
#include <limits>

#include "gwen/graph/report_and_run.hpp"

using namespace gwen;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    i32 n, m;
    std::cin >> n >> m;
    DirectedGraph<i64> g(n);
    for (i32 i = 0; i < m; ++i) {
        i32 u, v;
        i64 w;
        std::cin >> u >> v >> w;
        g.add_edge(u, v, w);
    }
    g.build();

    const auto dist = report_and_run(g);
    if (!dist) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }

    for (const auto& row : *dist) {
        for (i32 v = 0; v < n; ++v) {
            if (v != 0) std::cout << ' ';
            if (row[v] == std::numeric_limits<i64>::max())
                std::cout << "INF";
            else
                std::cout << row[v];
        }
        std::cout << '\n';
    }
}
