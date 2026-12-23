#include "gwen/graph/offline_dynamic_connectivity.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "gwen/types.hpp"

using namespace gwen;

TEST(OfflineDynamicConnectivityTest, RemovingAnEdgeFromACycle) {
    OfflineDynamicConnectivity dc(4);
    dc.query_same(0, 2);
    dc.add_edge(0, 1);
    dc.add_edge(1, 2);
    dc.add_edge(2, 0);
    dc.remove_edge(0, 2);
    dc.query_same(0, 2);
    dc.remove_edge(2, 1);
    dc.query_same(0, 2);
    dc.add_edge(2, 1);
    dc.query_same(0, 2);
    dc.query_same(0, 3);
    EXPECT_EQ(dc.solve(), (std::vector<bool>{false, true, false, true, false}));
}

TEST(OfflineDynamicConnectivityTest, ParallelEdgesAndSelfLoops) {
    OfflineDynamicConnectivity dc(2);
    dc.add_edge(0, 0);
    dc.add_edge(0, 1);
    dc.add_edge(1, 0);
    dc.remove_edge(1, 0);
    dc.query_same(0, 1);
    dc.remove_edge(0, 1);
    dc.query_same(0, 1);
    dc.remove_edge(0, 0);
    dc.query_same(0, 0);
    EXPECT_EQ(dc.solve(), (std::vector<bool>{true, false, true}));
}

TEST(OfflineDynamicConnectivityTest, EmptyOperationsAndRepeatedSolve) {
    EXPECT_TRUE(OfflineDynamicConnectivity(0).solve().empty());

    OfflineDynamicConnectivity dc(2);
    dc.add_edge(0, 1);
    dc.remove_edge(0, 1);
    EXPECT_TRUE(dc.solve().empty());

    dc.add_edge(0, 1);
    dc.query_same(0, 1);
    EXPECT_EQ(dc.solve(), (std::vector<bool>{true}));
    EXPECT_EQ(dc.solve(), (std::vector<bool>{true}));

    dc.remove_edge(0, 1);
    dc.query_same(0, 1);
    EXPECT_EQ(dc.solve(), (std::vector<bool>{true, false}));
}

TEST(OfflineDynamicConnectivityTest, RandomOperationsMatchBfs) {
    std::mt19937 rng(391);
    for (i32 n = 1; n <= 12; ++n) {
        OfflineDynamicConnectivity dc(n);
        std::vector multiplicity(n, std::vector<i32>(n));
        std::vector<bool> expected;
        std::uniform_int_distribution<i32> vertex(0, n - 1);

        for (i32 step = 0; step < 500; ++step) {
            const i32 u = vertex(rng);
            const i32 v = vertex(rng);
            auto& count = multiplicity[std::min(u, v)][std::max(u, v)];
            const auto operation = rng() % 3;
            if (operation == 0) {
                dc.add_edge(u, v);
                ++count;
            }
            else if (operation == 1 && count > 0) {
                dc.remove_edge(u, v);
                --count;
            }
            else {
                dc.query_same(u, v);
                std::vector<bool> seen(n);
                std::vector<i32> queue{u};
                seen[u] = true;
                for (usize i = 0; i < queue.size(); ++i) {
                    const i32 a = queue[i];
                    for (i32 b = 0; b < n; ++b) {
                        if (!seen[b] && multiplicity[std::min(a, b)][std::max(a, b)] > 0) {
                            seen[b] = true;
                            queue.push_back(b);
                        }
                    }
                }
                expected.push_back(seen[v]);
            }
        }
        EXPECT_EQ(dc.solve(), expected) << "頂点数 " << n;
    }
}
