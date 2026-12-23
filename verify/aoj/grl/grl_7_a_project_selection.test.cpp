#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_7_A"

#include <iostream>

#include "gwen/graph/project_selection.hpp"

int main() {
    using namespace gwen;
    i32 left, right, m;
    if (!(std::cin >> left >> right >> m)) return 0;
    ProjectSelection<i64> problem(left + right);
    // 左の頂点は値 0、右の頂点は値 1 のとき頂点被覆に含める。
    for (i32 i = 0; i < left; ++i) problem.add_unary_cost(i, 1, 0);
    for (i32 j = 0; j < right; ++j) problem.add_unary_cost(left + j, 0, 1);
    for (i32 i = 0; i < m; ++i) {
        i32 from, to;
        std::cin >> from >> to;
        problem.add_implication(from, left + to);
    }
    std::cout << problem.solve()->cost << '\n';
}
