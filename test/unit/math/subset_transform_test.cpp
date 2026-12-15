#include <bit>
#include <vector>

#include <gtest/gtest.h>

#include "gwen/math/subset_transform.hpp"

namespace gwen {
namespace {

TEST(SubsetTransformTest, AgreesWithDirectEnumeration) {
    const std::vector<i64> input{4, -1, 6, 2, 0, -3, 9, 1};
    std::vector<i64> subset_sum(8), superset_sum(8), subset_inverse(8), superset_inverse(8);
    for (usize mask = 0; mask < input.size(); ++mask) {
        for (usize other = 0; other < input.size(); ++other) {
            const i64 sign = std::popcount(mask ^ other) % 2 == 0 ? 1 : -1;
            if ((mask & other) == other) {
                subset_sum[mask] += input[other];
                subset_inverse[mask] += sign * input[other];
            }
            if ((mask & other) == mask) {
                superset_sum[mask] += input[other];
                superset_inverse[mask] += sign * input[other];
            }
        }
    }

    auto a = input;
    subset_zeta(a);
    EXPECT_EQ(a, subset_sum);
    subset_mobius(a);
    EXPECT_EQ(a, input);
    subset_mobius(a);
    EXPECT_EQ(a, subset_inverse);

    auto b = input;
    superset_zeta(b);
    EXPECT_EQ(b, superset_sum);
    superset_mobius(b);
    EXPECT_EQ(b, input);
    superset_mobius(b);
    EXPECT_EQ(b, superset_inverse);
}

TEST(SubsetTransformTest, SingletonIsUnchanged) {
    std::vector<i64> a{-7};
    subset_zeta(a);
    EXPECT_EQ(a[0], -7);
    subset_mobius(a);
    EXPECT_EQ(a[0], -7);
    superset_zeta(a);
    EXPECT_EQ(a[0], -7);
    superset_mobius(a);
    EXPECT_EQ(a[0], -7);
}

TEST(SubsetTransformTest, MaximumMonoid) {
    const std::vector<i64> input{-4, -2, -5, -3};
    auto a = input;
    subset_zeta_with<max_monoid<i64>>(a);
    EXPECT_EQ(a, (std::vector<i64>{-4, -2, -4, -2}));

    auto b = input;
    superset_zeta_with<max_monoid<i64>>(b);
    EXPECT_EQ(b, (std::vector<i64>{-2, -2, -3, -3}));
}

TEST(SubsetTransformTest, XorAbel) {
    const std::vector<bool> input{true, true, false, false};
    auto a = input;
    subset_zeta_with<xor_abel<bool>>(a);
    EXPECT_EQ(a, (std::vector<bool>{true, false, true, false}));
    subset_mobius_with<xor_abel<bool>>(a);
    EXPECT_EQ(a, input);

    auto b = input;
    superset_zeta_with<xor_abel<bool>>(b);
    EXPECT_EQ(b, (std::vector<bool>{false, true, false, false}));
    superset_mobius_with<xor_abel<bool>>(b);
    EXPECT_EQ(b, input);
}

struct rvalue_sum_abel {
    using S = i64;

    struct Result {
        S value;
        operator S() const { return value; }
    };

    static S e() { return 0; }
    static Result op(S&& lhs, S&& rhs) { return {lhs + rhs}; }
    static Result op(S&&, Result) = delete;
    static Result inv(S&& value) { return {-value}; }
};

TEST(SubsetTransformTest, RvalueOperationsWithConvertibleResults) {
    const std::vector<i64> input{2, 3, 5, 7};
    auto a = input;
    subset_zeta_with<rvalue_sum_abel>(a);
    EXPECT_EQ(a, (std::vector<i64>{2, 5, 7, 17}));
    subset_mobius_with<rvalue_sum_abel>(a);
    EXPECT_EQ(a, input);
}

}  // namespace
}  // namespace gwen
