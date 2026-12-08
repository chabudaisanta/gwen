#include "gwen/math/arbitrary_mod_binomial.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <vector>

#include "gwen/mod/modint.hpp"
#include "gwen/types.hpp"

namespace {

using gwen::ArbitraryModBinomial;
using gwen::i128;
using gwen::i32;
using gwen::i64;

TEST(ArbitraryModBinomialTest, MatchesPascalsTriangle) {
    constexpr i32 max_n = 80;
    for (i32 mod = 1; mod <= 128; ++mod) {
        const ArbitraryModBinomial binomial(mod);
        std::vector<i32> row(max_n + 1);
        row[0] = 1 % mod;
        for (i32 n = 0; n <= max_n; ++n) {
            for (i32 k = n; k > 0; --k) row[k] = (row[k] + row[k - 1]) % mod;
            for (i32 k = 0; k <= n; ++k) {
                ASSERT_EQ(binomial.comb(n, k), row[k]) << "mod=" << mod << " n=" << n << " k=" << k;
            }
        }
    }
}

TEST(ArbitraryModBinomialTest, HandlesLargeArguments) {
    constexpr i64 n = std::numeric_limits<i64>::max();
    const i128 exact = static_cast<i128>(n) * (n - 1) / 2;
    for (const i32 mod : {1, 2, 4, 8, 512, 729, 10'000'000, (i32{1} << 30) - 1}) {
        const ArbitraryModBinomial binomial(mod);
        EXPECT_EQ(binomial.comb(n, 0), 1 % mod);
        EXPECT_EQ(binomial.comb(n, 1), n % mod);
        EXPECT_EQ(binomial.comb(n, 2), static_cast<i32>(exact % mod));
        EXPECT_EQ(binomial.comb(n, n - 2), static_cast<i32>(exact % mod));
        EXPECT_EQ(binomial.comb(n, n), 1 % mod);
    }

    const ArbitraryModBinomial binomial(4);
    EXPECT_EQ(binomial.comb(i64{1} << 62, i64{1} << 61), 2);
}

TEST(ArbitraryModBinomialTest, HandlesPrecomputationBoundaries) {
    EXPECT_EQ(ArbitraryModBinomial(64, 0).comb(0, 0), 1);
    EXPECT_EQ(ArbitraryModBinomial(64, 16).comb(16, 8), 6);
    EXPECT_EQ(ArbitraryModBinomial(1'000'000'007, 16).comb(16, 8), 12'870);
    EXPECT_EQ(ArbitraryModBinomial(8, 7).comb(73, 2), 4);
}

TEST(ArbitraryModBinomialTest, ReturnsZeroOutsideTheBinomialRange) {
    const ArbitraryModBinomial binomial(12, 0);
    EXPECT_EQ(binomial.comb(-3, -4), 0);
    EXPECT_EQ(binomial.comb(-1, 0), 0);
    EXPECT_EQ(binomial.comb(2, -1), 0);
    EXPECT_EQ(binomial.comb(2, 3), 0);
    EXPECT_EQ(ArbitraryModBinomial(1, 0).comb(std::numeric_limits<i64>::max(), 0), 0);
}

TEST(ArbitraryModBinomialTest, KeepsEachModulusIndependent) {
    using gwen::DynamicModInt64;
    const auto original_mod = DynamicModInt64::mod();
    DynamicModInt64::set_mod(17);
    const DynamicModInt64 value(16);
    const ArbitraryModBinomial mod_12(12);
    const ArbitraryModBinomial mod_25(25);
    EXPECT_EQ(mod_12.comb(8, 3), 8);
    EXPECT_EQ(mod_25.comb(8, 3), 6);
    EXPECT_EQ(mod_12.comb(9, 3), 0);
    EXPECT_EQ(DynamicModInt64::mod(), 17u);
    EXPECT_EQ(value.val(), 16u);
    DynamicModInt64::set_mod(original_mod);
}

}  // namespace
