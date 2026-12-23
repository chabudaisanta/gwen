#include <gtest/gtest.h>

#include "gwen/graph/scc.hpp"

using namespace gwen;

TEST(StronglyConnectedComponentsTest, EmptyGraph) {
    DirectedGraph<i32> g(0);
    g.build();
    const StronglyConnectedComponents scc(g);

    EXPECT_TRUE(scc.components().empty());
    EXPECT_EQ(scc.condensation().size(), 0);
    EXPECT_TRUE(scc.condensation().all_edges().empty());
}

TEST(StronglyConnectedComponentsTest, CondensationRemovesLoopsAndParallelEdges) {
    DirectedGraph<i64> g(6);
    g.add_edge(0, 1);
    g.add_edge(1, 0);
    g.add_edge(2, 3);
    g.add_edge(3, 2);
    g.add_edge(2, 2);
    g.add_edge(0, 2);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    g.add_edge(3, 4);
    g.add_edge(1, 4);
    g.build();
    const StronglyConnectedComponents scc(g);

    const i32 first = scc.component_id(0);
    const i32 second = scc.component_id(2);
    const i32 third = scc.component_id(4);
    const i32 isolated = scc.component_id(5);
    EXPECT_EQ(first, scc.component_id(1));
    EXPECT_EQ(second, scc.component_id(3));
    EXPECT_LT(first, second);
    EXPECT_LT(second, third);
    EXPECT_NE(isolated, first);
    EXPECT_NE(isolated, second);
    EXPECT_NE(isolated, third);

    const auto& components = scc.components();
    ASSERT_EQ(components.size(), 4);
    EXPECT_EQ(components[first].size(), 2);
    EXPECT_EQ(components[second].size(), 2);
    EXPECT_EQ(components[third], std::vector<i32>{4});
    EXPECT_EQ(components[isolated], std::vector<i32>{5});
    for (usize id = 0; id < components.size(); ++id) {
        for (i32 vertex : components[id]) EXPECT_EQ(scc.component_id(vertex), static_cast<i32>(id));
    }

    const auto& dag = scc.condensation();
    EXPECT_EQ(dag.size(), 4);
    ASSERT_EQ(dag.edges(first).size(), 2);
    EXPECT_NE(dag.edges(first)[0].v, dag.edges(first)[1].v);
    for (const auto& e : dag.edges(first)) EXPECT_TRUE(e.v == second || e.v == third);
    ASSERT_EQ(dag.edges(second).size(), 1);
    EXPECT_EQ(dag.edges(second).front().v, third);
    EXPECT_TRUE(dag.edges(third).empty());
    EXPECT_TRUE(dag.edges(isolated).empty());
    for (const auto& e : dag.all_edges()) EXPECT_EQ(e.w, 1);
}

TEST(StronglyConnectedComponentsTest, LongPath) {
    constexpr i32 n = 100'000;
    DirectedGraph<i32> g(n);
    for (i32 u = 0; u + 1 < n; ++u) g.add_edge(u, u + 1);
    g.build();
    const StronglyConnectedComponents scc(g);

    EXPECT_EQ(scc.components().size(), static_cast<usize>(n));
    EXPECT_EQ(scc.component_id(0), 0);
    EXPECT_EQ(scc.component_id(n - 1), n - 1);
    EXPECT_EQ(scc.condensation().all_edges().size(), static_cast<usize>(n - 1));
}
