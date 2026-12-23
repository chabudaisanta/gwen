#include <gtest/gtest.h>

#include "gwen/graph/topological_sort.hpp"

using namespace gwen;

TEST(TopologicalSortTest, EmptyGraph) {
    DirectedGraph<i32> g(0);
    g.build();
    const auto order = topological_sort(g);

    ASSERT_TRUE(order.has_value());
    EXPECT_TRUE(order->empty());
}

TEST(TopologicalSortTest, DisconnectedDagWithParallelEdges) {
    DirectedGraph<i64> g(6);
    g.add_edge(4, 1);
    g.add_edge(4, 1);
    g.add_edge(3, 1);
    g.add_edge(1, 0);
    g.add_edge(2, 0);
    g.build();
    const auto order = topological_sort(g);

    ASSERT_TRUE(order.has_value());
    ASSERT_EQ(order->size(), static_cast<usize>(g.size()));
    std::vector<i32> position(g.size(), -1);
    for (i32 i = 0; i < g.size(); ++i) {
        const i32 vertex = (*order)[i];
        ASSERT_GE(vertex, 0);
        ASSERT_LT(vertex, g.size());
        EXPECT_EQ(position[vertex], -1);
        position[vertex] = i;
    }
    for (const auto& e : g.all_edges()) EXPECT_LT(position[e.u], position[e.v]);
}

TEST(TopologicalSortTest, RejectsCycleInDisconnectedComponent) {
    DirectedGraph<i32> g(4);
    g.add_edge(0, 1);
    g.add_edge(2, 3);
    g.add_edge(3, 2);
    g.build();

    EXPECT_EQ(topological_sort(g), std::nullopt);
}

TEST(TopologicalSortTest, RejectsSelfLoop) {
    DirectedGraph<i32> g(1);
    g.add_edge(0, 0);
    g.build();

    EXPECT_EQ(topological_sort(g), std::nullopt);
}
