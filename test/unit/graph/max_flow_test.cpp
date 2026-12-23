#include "gwen/graph/max_flow.hpp"

#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <random>

namespace {
using namespace gwen;

template <class Flow> void check_max_flow() {
    std::mt19937 random(42);
    for (i32 trial = 0; trial < 300; ++trial) {
        const i32 n = 2 + random() % 6;
        const i32 sink = n - 1;
        Flow network(n);
        std::vector<std::array<i32, 3>> edges;

        for (i32 batch = 0; batch < 2; ++batch) {
            for (i32 i = 0; i < 15; ++i) {
                const i32 from = random() % n;
                const i32 to = random() % n;
                const i32 capacity = random() % 10;
                EXPECT_EQ(network.add_edge(from, to, capacity), edges.size());
                edges.push_back({from, to, capacity});
            }
            i64 expected = std::numeric_limits<i64>::max();
            for (i32 mask = 1; mask < (1 << sink); mask += 2) {
                i64 cut = 0;
                for (const auto& [from, to, capacity] : edges) {
                    if ((mask >> from & 1) && !(mask >> to & 1)) cut += capacity;
                }
                expected = std::min(expected, cut);
            }
            i64 previous = 0;
            for (usize i = 0; i < edges.size(); ++i) {
                const auto edge = network.get_edge(i);
                if (edge.from == 0) previous += edge.flow;
                if (edge.to == 0) previous -= edge.flow;
            }
            EXPECT_EQ(network.max_flow(0, sink), expected - previous);
            EXPECT_EQ(network.max_flow(0, sink), 0);
            const auto cut = network.min_cut(0);
            EXPECT_TRUE(cut[0]);
            EXPECT_FALSE(cut[sink]);
            i64 cut_capacity = 0;
            std::vector<i64> balance(n);
            for (usize i = 0; i < edges.size(); ++i) {
                const auto [from, to, capacity] = edges[i];
                const auto edge = network.get_edge(i);
                EXPECT_EQ(edge.from, from);
                EXPECT_EQ(edge.to, to);
                EXPECT_EQ(edge.capacity, capacity);
                EXPECT_GE(edge.flow, 0u);
                EXPECT_LE(edge.flow, edge.capacity);
                balance[from] -= static_cast<i64>(edge.flow);
                balance[to] += static_cast<i64>(edge.flow);
                if (cut[from] && !cut[to]) cut_capacity += capacity;
            }
            EXPECT_EQ(cut_capacity, expected);
            EXPECT_EQ(balance[0], -expected);
            EXPECT_EQ(balance[sink], expected);
            for (i32 v = 1; v < sink; ++v) EXPECT_EQ(balance[v], 0);
        }
    }
}
}  // namespace

TEST(MaxFlowTest, Dinic) { check_max_flow<gwen::Dinic<gwen::u64>>(); }

TEST(MaxFlowTest, PushRelabel) { check_max_flow<gwen::PushRelabel<gwen::u64>>(); }
