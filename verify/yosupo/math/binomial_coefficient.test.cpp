#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient"

#include <iostream>

#include "gwen/math/arbitrary_mod_binomial.hpp"
#include "gwen/types.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    gwen::i32 t, mod;
    std::cin >> t >> mod;
    const gwen::ArbitraryModBinomial binomial(mod);
    while (t--) {
        gwen::i64 n, k;
        std::cin >> n >> k;
        std::cout << binomial.comb(n, k) << '\n';
    }
}
