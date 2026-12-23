#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_3_D"

#include <algorithm>
#include <iostream>

#include "gwen/math/prime.hpp"

int main() {
    gwen::u64 a, b, c;
    if (!(std::cin >> a >> b >> c)) return 0;

    if (a == 1 && b >= c) {
        std::cout << gwen::count_divisors(c) << '\n';
    } else {
        const auto divisors = gwen::divisors(c);
        const auto first = std::lower_bound(divisors.begin(), divisors.end(), a);
        const auto last = std::upper_bound(first, divisors.end(), b);
        std::cout << last - first << '\n';
    }
}
