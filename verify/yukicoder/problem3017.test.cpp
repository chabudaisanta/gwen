#define PROBLEM "https://yukicoder.me/problems/no/3017"

#include "gwen/ds/interval_set.hpp"

#include <iostream>

#include "gwen/types.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    gwen::i32 n;
    std::cin >> n;
    gwen::IntervalSet<> intervals;
    gwen::u64 covered = 0;
    for (gwen::i32 i = 0; i < n; ++i) {
        gwen::i64 height;
        std::cin >> height;
        if (i % 2 == 0) {
            covered += intervals.insert(0, height);
        } else {
            covered -= intervals.erase(0, height);
        }
        std::cout << covered << '\n';
    }
    return 0;
}
