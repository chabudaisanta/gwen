#include "gwen/graph/report_and_run.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <optional>
#include <random>
#include <ranges>
#include <vector>

namespace {

using namespace gwen;
using Matrix = std::vector<std::vector<i64>>;
constexpr i64 inf = std::numeric_limits<i64>::max();

std::optional<Matrix> floyd_warshall_reference(const DirectedGraph<i64>& g) {
    const i32 n = g.size();
    Matrix dist(n, std::vector<i64>(n, inf));
    for (i32 u = 0; u < n; ++u) {
        dist[u][u] = 0;
        for (const auto& e : g.edges(u)) dist[u][e.v] = std::min(dist[u][e.v], e.w);
        if (dist[u][u] < 0) return std::nullopt;
    }
    for (i32 k = 0; k < n; ++k) {
        for (i32 u = 0; u < n; ++u) {
            for (i32 v = 0; v < n; ++v) {
                if (dist[u][k] == inf || dist[k][v] == inf) continue;
                dist[u][v] = std::min(dist[u][v], dist[u][k] + dist[k][v]);
            }
            if (dist[u][u] < 0) return std::nullopt;
        }
    }
    return dist;
}

TEST(ReportAndRunTest, EmptyAndIsolatedVertices) {
    DirectedGraph<i64> empty(0);
    empty.build();
    EXPECT_EQ(report_and_run(empty), Matrix{});

    DirectedGraph<i64> isolated(3);
    isolated.build();
    EXPECT_EQ(report_and_run(isolated), (Matrix{{0, inf, inf}, {inf, 0, inf}, {inf, inf, 0}}));
}

TEST(ReportAndRunTest, NegativeEdgesAndDisconnectedVertices) {
    DirectedGraph<i64> g(5, {{0, 1, -5}, {1, 2, 2}, {2, 1, 0}, {0, 2, 7}, {3, 4, -1}});
    EXPECT_EQ(report_and_run(g), (Matrix{{0, -5, -3, inf, inf},
                                         {inf, 0, 2, inf, inf},
                                         {inf, 0, 0, inf, inf},
                                         {inf, inf, inf, 0, -1},
                                         {inf, inf, inf, inf, 0}}));
}

TEST(ReportAndRunTest, NegativeCyclesInAnyComponent) {
    DirectedGraph<i64> disconnected(5, {{0, 1, 8}, {2, 3, 2}, {3, 4, -4}, {4, 2, 1}});
    EXPECT_EQ(report_and_run(disconnected), std::nullopt);

    DirectedGraph<i64> self_loop(1, {{0, 0, -1}});
    EXPECT_EQ(report_and_run(self_loop), std::nullopt);

    NonDirectedGraph<i64> undirected(2, {{0, 1, -1}});
    EXPECT_EQ(report_and_run(undirected), std::nullopt);
}

TEST(ReportAndRunTest, ZeroWeightCyclesAndTies) {
    DirectedGraph<i64> g(
        6, {{5, 4, 0}, {5, 3, 0}, {4, 3, 0}, {3, 4, 0}, {4, 1, 0}, {3, 2, 0}, {2, 0, 0}, {1, 0, 0}, {0, 0, 0}});
    auto result = report_and_run(g);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ((*result)[5], (std::vector<i64>{0, 0, 0, 0, 0, 0}));
    EXPECT_EQ(result, floyd_warshall_reference(g));
}

TEST(ReportAndRunTest, AdditionalReportPreventsSettlingALongerPath) {
    // 0 が距離 1 の候補 3 を確定する前に、1 から候補 2 の通知を受ける必要がある。
    DirectedGraph<i64> g(4, {{0, 1, 0}, {0, 3, 1}, {1, 0, 0}, {1, 2, 0}, {2, 3, 0}});
    auto result = report_and_run(g);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ((*result)[0][3], 0);
    EXPECT_EQ(result, floyd_warshall_reference(g));
}

TEST(ReportAndRunTest, InterleavedParallelEdgesAndSelfLoops) {
    DirectedGraph<i64> g(4, {{0, 1, 8},
                             {0, 2, 2},
                             {0, 1, -3},
                             {0, 0, 0},
                             {0, 1, 4},
                             {1, 2, 1},
                             {1, 1, 2},
                             {1, 1, 0},
                             {2, 3, 3},
                             {2, 1, 2},
                             {2, 3, 2}});
    EXPECT_EQ(report_and_run(g), (Matrix{{0, -3, -2, 0}, {inf, 0, 1, 3}, {inf, 2, 0, 2}, {inf, inf, inf, 0}}));
}

TEST(ReportAndRunTest, SparseGraphWithHighInAndOutDegreeAndParallelEdges) {
    DirectedGraph<i64> g(24);
    for (i32 v = 1; v < g.size(); ++v) {
        if (v % 2 == 0) {
            g.add_edge(v, 0, -v);
            g.add_edge(v, 0, 1);
        }
        else {
            g.add_edge(0, v, 2 * v);
            g.add_edge(0, v, v);
        }
    }
    g.build();

    auto result = report_and_run(g);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ((*result)[22][1], -21);
    EXPECT_EQ((*result)[2][23], 21);
    EXPECT_EQ((*result)[1][22], inf);
    EXPECT_EQ(result, floyd_warshall_reference(g));
}

TEST(ReportAndRunTest, DenseGraphWithNegativeEdges) {
    constexpr i32 n = 8;
    DirectedGraph<i64> g(n);
    for (i32 u = 0; u < n; ++u) {
        for (i32 v = 0; v < n; ++v) {
            if (u != v) g.add_edge(u, v, 3 + v - u);
        }
    }
    g.build();

    auto result = report_and_run(g);
    ASSERT_TRUE(result.has_value());
    for (i32 u = 0; u < n; ++u) {
        for (i32 v = 0; v < n; ++v) EXPECT_EQ((*result)[u][v], u == v ? 0 : 3 + v - u);
    }
}

TEST(ReportAndRunTest, WideIntermediateDistances) {
    constexpr i64 min = std::numeric_limits<i64>::min();
    DirectedGraph<i64> g(4, {{0, 1, min}, {1, 3, inf - 1}, {2, 1, inf - 1}, {0, 3, inf - 3}, {2, 3, 7}});
    EXPECT_EQ(report_and_run(g),
              (Matrix{{0, min, inf, -2}, {inf, 0, inf, inf - 1}, {inf, inf - 1, 0, 7}, {inf, inf, inf, 0}}));
}

TEST(ReportAndRunTest, UndirectedGraph) {
    NonDirectedGraph<i32> g(3, {{0, 1, 2}, {1, 2, 3}});
    EXPECT_EQ(report_and_run(g), (std::vector<std::vector<i32>>{{0, 2, 5}, {2, 0, 3}, {5, 3, 0}}));
}

struct EdgeProxy {
    const Edge<i64>& edge;
    operator const Edge<i64>&() const { return edge; }
};

struct ProxyGraph {
    using weight_type = i64;
    using edge_type = Edge<i64>;

    DirectedGraph<i64> graph;

    i32 size() const { return graph.size(); }
    auto edges(i32 u) const {
        return graph.edges(u) | std::views::transform([](const edge_type& e) { return EdgeProxy{e}; });
    }
    auto adjacent(i32 u) const { return graph.adjacent(u); }
};

TEST(ReportAndRunTest, GraphWithEdgeProxies) {
    ProxyGraph g{DirectedGraph<i64>(2, {{0, 1, -7}})};
    EXPECT_EQ(report_and_run(g), (Matrix{{0, -7}, {inf, 0}}));
}

TEST(ReportAndRunTest, RandomGraphsAgainstFloydWarshall) {
    std::mt19937 rng(20261208);
    for (i32 trial = 0; trial < 180; ++trial) {
        SCOPED_TRACE(trial);
        const i32 n = std::uniform_int_distribution<i32>(2, 24)(rng);
        const i32 edge_counts[] = {n, 3 * n, n * n / 2};
        const i32 m = edge_counts[trial % 3];
        std::uniform_int_distribution<i32> vertex(0, n - 1);
        std::uniform_int_distribution<i64> weight(0, trial % 2 == 0 ? 2 : 9);
        std::vector<i64> potential(n);
        for (auto& p : potential) p = weight(rng);

        DirectedGraph<i64> g(n);
        for (i32 i = 0; i < m; ++i) {
            const i32 u = vertex(rng);
            const i32 v = vertex(rng);
            g.add_edge(u, v, weight(rng) + potential[v] - potential[u]);
        }
        if (trial % 7 == 0) {
            g.add_edge(0, 1, -1);
            g.add_edge(1, 0, -1);
        }
        g.build();

        ASSERT_EQ(report_and_run(g), floyd_warshall_reference(g));
    }
}

}  // namespace
