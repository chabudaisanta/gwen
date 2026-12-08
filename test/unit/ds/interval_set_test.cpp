#include "gwen/ds/interval_set.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "gwen/types.hpp"

namespace {

using gwen::i32;
using gwen::i64;
using gwen::IntervalSet;
using gwen::u64;
using gwen::usize;
using Interval = IntervalSet<>::value_type;

TEST(IntervalSet, EmptyAndEmptyIntervals) {
    IntervalSet<> intervals;
    EXPECT_TRUE(intervals.empty());
    EXPECT_EQ(intervals.size(), 0U);
    EXPECT_EQ(intervals.begin(), intervals.end());
    EXPECT_EQ(intervals.find(-2), intervals.end());
    EXPECT_FALSE(intervals.contains(-2));
    EXPECT_FALSE(intervals.contains(-2, 0));
    EXPECT_TRUE(intervals.contains(-2, -2));
    EXPECT_EQ(intervals.insert(-2, -2), 0U);
    EXPECT_EQ(intervals.erase(-2, -2), 0U);
    EXPECT_EQ(intervals.mex(), 0);
    EXPECT_EQ(intervals.mex(-2), -2);
    EXPECT_TRUE(intervals.empty());
}

TEST(IntervalSet, MergesOverlappingAndAdjacentIntervals) {
    IntervalSet<> intervals;
    EXPECT_EQ(intervals.insert(-5, -2), 3U);
    EXPECT_EQ(intervals.insert(1, 4), 3U);
    EXPECT_EQ(intervals.insert(7, 9), 2U);
    EXPECT_EQ(intervals.insert(12), 1U);
    const auto unaffected = intervals.find(12);
    ASSERT_NE(unaffected, intervals.end());

    EXPECT_EQ(intervals.insert(-2, 7), 6U);
    auto merged = intervals.find(0);
    ASSERT_NE(merged, intervals.end());
    EXPECT_EQ(*merged, (Interval{-5, 9}));
    EXPECT_EQ(intervals.insert(-1), 0U);
    EXPECT_EQ(intervals.insert(-2, 4), 0U);
    EXPECT_EQ(intervals.find(0), merged);

    EXPECT_EQ(intervals.insert(9), 1U);
    EXPECT_EQ(intervals.find(12), unaffected);
    EXPECT_EQ(intervals.size(), 2U);
    EXPECT_TRUE(intervals.contains(-5, 10));
    EXPECT_FALSE(intervals.contains(9, 13));
    EXPECT_EQ(intervals.find(10), intervals.end());
    EXPECT_EQ(intervals.mex(), 10);
    EXPECT_EQ(intervals.mex(10), 10);
    EXPECT_EQ(intervals.mex(12), 13);
    EXPECT_EQ((std::vector<Interval>{intervals.begin(), intervals.end()}),
              (std::vector<Interval>{{-5, 10}, {12, 13}}));
}

TEST(IntervalSet, ErasesAndSplitsIntervals) {
    IntervalSet<> intervals;
    intervals.insert(0, 12);
    intervals.insert(15, 18);
    intervals.insert(22);
    const auto unaffected = intervals.find(22);
    ASSERT_NE(unaffected, intervals.end());

    EXPECT_EQ(intervals.erase(3, 8), 5U);
    EXPECT_EQ((std::vector<Interval>{intervals.begin(), intervals.end()}),
              (std::vector<Interval>{{0, 3}, {8, 12}, {15, 18}, {22, 23}}));
    EXPECT_EQ(intervals.erase(12, 15), 0U);
    EXPECT_EQ(intervals.erase(2, 16), 6U);
    EXPECT_EQ(intervals.find(22), unaffected);
    EXPECT_EQ((std::vector<Interval>{intervals.begin(), intervals.end()}),
              (std::vector<Interval>{{0, 2}, {16, 18}, {22, 23}}));
    EXPECT_EQ(intervals.erase(16), 1U);
    EXPECT_EQ(intervals.erase(16), 0U);
    EXPECT_EQ(intervals.erase(0, 23), 4U);
    EXPECT_TRUE(intervals.empty());
}

TEST(IntervalSet, SignedLimits) {
    constexpr i64 lowest = std::numeric_limits<i64>::lowest();
    constexpr i64 highest = std::numeric_limits<i64>::max();
    IntervalSet<i64> intervals;

    EXPECT_EQ(intervals.insert(lowest, highest), std::numeric_limits<u64>::max());
    EXPECT_TRUE(intervals.contains(lowest, highest));
    EXPECT_FALSE(intervals.contains(highest));
    EXPECT_TRUE(intervals.contains(highest, highest));
    EXPECT_EQ(intervals.mex(lowest), highest);
    EXPECT_EQ(intervals.mex(highest), highest);
    EXPECT_THROW(intervals.insert(highest), std::out_of_range);
    EXPECT_EQ(intervals.erase(highest), 0U);
    EXPECT_EQ(intervals.erase(lowest), 1U);
    EXPECT_EQ(intervals.erase(highest - 1), 1U);
    EXPECT_EQ(intervals.erase(-1, 1), 2U);
    EXPECT_EQ(intervals.mex(lowest + 1), -1);
    EXPECT_EQ(intervals.mex(1), highest - 1);
    EXPECT_EQ(intervals.erase(lowest, highest), std::numeric_limits<u64>::max() - 4);
    EXPECT_TRUE(intervals.empty());
}

TEST(IntervalSet, UnsignedLimits) {
    constexpr u64 highest = std::numeric_limits<u64>::max();
    IntervalSet<u64> intervals;

    EXPECT_EQ(intervals.insert(highest - 2, highest), 2U);
    EXPECT_EQ(intervals.insert(0, highest - 2), highest - 2);
    EXPECT_EQ(intervals.size(), 1U);
    EXPECT_EQ(intervals.mex(), highest);
    EXPECT_EQ(intervals.erase(1, highest - 1), highest - 2);
    EXPECT_EQ(intervals.mex(), 1U);
    EXPECT_EQ(intervals.mex(highest - 1), highest);
    EXPECT_EQ(intervals.erase(highest), 0U);
    EXPECT_THROW(intervals.insert(highest), std::out_of_range);
}

TEST(IntervalSet, NarrowSignedCoordinates) {
    constexpr auto lowest = std::numeric_limits<std::int8_t>::lowest();
    constexpr auto highest = std::numeric_limits<std::int8_t>::max();
    IntervalSet<std::int8_t> intervals;

    EXPECT_EQ(intervals.insert(lowest, highest), std::numeric_limits<std::uint8_t>::max());
    EXPECT_EQ(intervals.erase(-1, 1), 2U);
    EXPECT_EQ(intervals.mex(lowest), -1);
    EXPECT_EQ(intervals.insert(-1), 1U);
    EXPECT_EQ(intervals.mex(lowest), 0);
}

TEST(IntervalSet, AgreesWithNaiveSet) {
    IntervalSet<> intervals;
    std::set<i64> expected;
    std::mt19937 rng(20261208);
    std::uniform_int_distribution<i32> coordinate(-16, 16);
    std::uniform_int_distribution<i32> operation(0, 3);
    for (i32 step = 0; step < 1000; ++step) {
        SCOPED_TRACE(step);
        const i64 first = coordinate(rng);
        const i64 second = coordinate(rng);
        const auto [left, right] = std::minmax(first, second);
        switch (operation(rng)) {
        case 0: {
            usize added = 0;
            for (i64 x = left; x < right; ++x) added += expected.insert(x).second;
            EXPECT_EQ(intervals.insert(left, right), added);
            break;
        }
        case 1: {
            usize removed = 0;
            for (i64 x = left; x < right; ++x) removed += expected.erase(x);
            EXPECT_EQ(intervals.erase(left, right), removed);
            break;
        }
        case 2:
            EXPECT_EQ(intervals.insert(first), expected.insert(first).second);
            break;
        case 3:
            EXPECT_EQ(intervals.erase(first), expected.erase(first));
            break;
        }

        std::vector<Interval> runs;
        for (i64 x : expected) {
            if (!runs.empty() && runs.back().second == x) {
                ++runs.back().second;
            } else {
                runs.emplace_back(x, x + 1);
            }
        }
        EXPECT_EQ((std::vector<Interval>{intervals.begin(), intervals.end()}), runs);
        EXPECT_EQ(intervals.size(), runs.size());
        EXPECT_EQ(intervals.empty(), expected.empty());
        bool covered = true;
        for (i64 x = left; x < right; ++x) covered &= expected.contains(x);
        EXPECT_EQ(intervals.contains(left, right), covered);
        for (i64 x = -17; x <= 17; ++x) {
            EXPECT_EQ(intervals.contains(x), expected.contains(x));
            i64 mex = x;
            while (expected.contains(mex)) ++mex;
            EXPECT_EQ(intervals.mex(x), mex);
        }
    }
}

}  // namespace
