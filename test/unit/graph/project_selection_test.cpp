#include "gwen/graph/project_selection.hpp"

#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <random>

namespace {
using namespace gwen;

template <class Flow> void check_project_selection() {
    std::mt19937 random(43);
    for (i32 trial = 0; trial < 150; ++trial) {
        ProjectSelection<i64, Flow> problem(4);
        const i64 unary = static_cast<i32>(random() % 17) - 8;
        const i64 a = static_cast<i32>(random() % 17) - 8;
        const i64 b = static_cast<i32>(random() % 17) - 8;
        const i64 c = static_cast<i32>(random() % 17) - 8;
        const i64 d = b + c - a - static_cast<i64>(random() % 10);
        const bool value = random() % 2;
        const i64 penalty = random() % 10;
        const i64 reward = random() % 10;
        constexpr std::array<i32, 3> group{0, 2, 3};

        problem.add_unary_cost(0, unary, -unary);
        const std::array<std::array<i64, 2>, 2> cost{{{a, b}, {c, d}}};
        problem.add_pairwise_cost(1, 2, cost);
        problem.add_pairwise_cost(2, 2, {{{-1, -100}, {-100, -2}}});
        problem.add_any_penalty(group, value, penalty);
        problem.add_all_reward(group, value, reward);
        problem.add_any_penalty({}, value, 100);
        problem.add_all_reward({}, value, 3);
        problem.add_implication(1, 3);
        problem.fix(2, value);

        auto evaluate = [&](const auto& x) {
            const bool any = x[0] == value || x[2] == value || x[3] == value;
            const bool all = x[0] == value && x[2] == value && x[3] == value;
            return (x[0] ? -unary : unary) + cost[x[1]][x[2]] + (x[2] ? -2 : -1) + (any ? penalty : 0) -
                   (all ? reward : 0) - 3;
        };

        i64 expected = std::numeric_limits<i64>::max();
        for (i32 mask = 0; mask < 16; ++mask) {
            std::array<bool, 4> x{};
            for (i32 i = 0; i < 4; ++i) x[i] = mask >> i & 1;
            if (x[2] != value || (x[1] && !x[3])) continue;
            expected = std::min(expected, evaluate(x));
        }
        const auto result = problem.solve();
        ASSERT_TRUE(result);
        EXPECT_EQ(result->cost, expected);
        EXPECT_EQ(result->values[2], value);
        EXPECT_TRUE(!result->values[1] || result->values[3]);
        EXPECT_EQ(evaluate(result->values), expected);
        EXPECT_EQ(problem.solve()->cost, expected);

        problem.fix(2, !value);
        EXPECT_FALSE(problem.solve());
    }

    ProjectSelection<i64, Flow> empty(0);
    const auto result = empty.solve();
    ASSERT_TRUE(result);
    EXPECT_EQ(result->cost, 0);
    EXPECT_TRUE(result->values.empty());
}
}  // namespace

TEST(ProjectSelectionTest, Dinic) { check_project_selection<gwen::Dinic<gwen::i64>>(); }

TEST(ProjectSelectionTest, PushRelabel) { check_project_selection<gwen::PushRelabel<gwen::i64>>(); }

TEST(ProjectSelectionTest, LargeHardCapacitiesWithPushRelabel) {
    using namespace gwen;
    ProjectSelection<i32, PushRelabel<i32>> problem(2);
    const i32 penalty = std::numeric_limits<i32>::max() - 1;
    problem.add_unary_cost(0, 0, penalty);
    problem.fix(0, true);
    problem.fix(1, true);

    const auto result = problem.solve();
    ASSERT_TRUE(result);
    EXPECT_EQ(result->cost, penalty);
    EXPECT_EQ(result->values, (std::vector<bool>{true, true}));
}
