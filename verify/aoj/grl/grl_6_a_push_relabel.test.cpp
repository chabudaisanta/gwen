#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A"

#include <iostream>

#include "gwen/graph/max_flow.hpp"

int main() {
    using namespace gwen;
    i32 n, m;
    if (!(std::cin >> n >> m)) return 0;
    PushRelabel<i64> flow(n);
    for (i32 i = 0; i < m; ++i) {
        i32 from, to;
        i64 capacity;
        std::cin >> from >> to >> capacity;
        flow.add_edge(from, to, capacity);
    }
    std::cout << flow.max_flow(0, n - 1) << '\n';
}
