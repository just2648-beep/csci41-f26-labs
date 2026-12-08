#include "GraphTraversalInt.hpp"
#include "test_framework.hpp"
#include "test_helpers.hpp"

#include <iostream>
#include <vector>

static std::vector<TestCase> makePublicTests() {
    std::vector<TestCase> tests;

    tests.push_back({"constructor_empty_state", []() {
        GraphTraversalInt graph(5);
        expectEq(graph.vertexCount(), 5, "vertex count");
        expectEq(graph.edgeCount(), 0, "new graph edge count");
        expectVectorEq(graph.neighbors(0), {}, "new graph neighbors");
    }});

    tests.push_back({"add_edges_and_has_edge", []() {
        GraphTraversalInt graph(4);
        graph.addUndirectedEdge(0, 1);
        graph.addUndirectedEdge(0, 2);
        expectEq(graph.edgeCount(), 2, "edge count after two unique edges");
        expectTrue(graph.hasEdge(0, 1), "0 should connect to 1");
        expectTrue(graph.hasEdge(1, 0), "undirected edge should work backward");
        expectTrue(graph.hasEdge(0, 2), "0 should connect to 2");
        expectFalse(graph.hasEdge(1, 2), "1 should not connect to 2");
    }});

    tests.push_back({"neighbors_are_sorted", []() {
        GraphTraversalInt graph(6);
        graph.addUndirectedEdge(3, 5);
        graph.addUndirectedEdge(3, 1);
        graph.addUndirectedEdge(3, 4);
        graph.addUndirectedEdge(3, 0);
        expectVectorEq(graph.neighbors(3), {0, 1, 4, 5}, "neighbors should be sorted");
    }});

    tests.push_back({"row_sizes_add_up_to_twice_the_edges", []() {
        GraphTraversalInt graph = makeLectureGraph();
        int entries = 0;
        for (int v = 0; v < graph.vertexCount(); ++v) {
            entries += static_cast<int>(graph.neighbors(v).size());
        }
        expectEq(graph.edgeCount(), 8, "lecture graph edge count");
        expectEq(entries, 2 * graph.edgeCount(), "every edge is stored in both rows: total row entries");
    }});

    tests.push_back({"bfs_lecture_graph", []() {
        GraphTraversalInt graph = makeLectureGraph();
        expectVectorEq(graph.bfsOrder(0), {0, 2, 4, 1, 3, 5}, "BFS order from lecture graph");
    }});

    tests.push_back({"bfs_lecture_graph_from_5", []() {
        GraphTraversalInt graph = makeLectureGraph();
        expectVectorEq(graph.bfsOrder(5), {5, 1, 2, 3, 4, 0}, "BFS order from 5");
    }});

    tests.push_back({"bfs_stays_in_its_component", []() {
        GraphTraversalInt graph(6);
        graph.addUndirectedEdge(0, 1);
        graph.addUndirectedEdge(1, 2);
        graph.addUndirectedEdge(3, 4);
        expectVectorEq(graph.bfsOrder(0), {0, 1, 2}, "BFS from 0 reaches only 0, 1, 2");
        expectVectorEq(graph.bfsOrder(5), {5}, "BFS from an isolated vertex");
    }});

    tests.push_back({"path_exists_true_and_false", []() {
        GraphTraversalInt graph(6);
        graph.addUndirectedEdge(0, 1);
        graph.addUndirectedEdge(1, 2);
        graph.addUndirectedEdge(3, 4);
        expectTrue(graph.pathExists(0, 2), "path 0 to 2 should exist");
        expectFalse(graph.pathExists(0, 4), "path 0 to 4 should not exist");
    }});

    tests.push_back({"path_to_itself", []() {
        GraphTraversalInt graph(4);
        graph.addUndirectedEdge(0, 1);
        expectTrue(graph.pathExists(0, 0), "a vertex with edges reaches itself");
        expectTrue(graph.pathExists(3, 3), "an isolated vertex reaches itself");
    }});

    tests.push_back({"invalid_vertices_throw", []() {
        GraphTraversalInt graph(3);
        expectThrowsOutOfRange([&]() { graph.addUndirectedEdge(-1, 2); }, "add edge negative vertex");
        expectThrowsOutOfRange([&]() { graph.hasEdge(0, 3); }, "hasEdge out of range vertex");
        expectThrowsOutOfRange([&]() { graph.neighbors(4); }, "neighbors out of range vertex");
        expectThrowsOutOfRange([&]() { graph.bfsOrder(-2); }, "BFS out of range start");
    }});

    return tests;
}

int main() {
    std::vector<TestCase> tests = makePublicTests();
    int passed = 0;
    for (const TestCase& test : tests) {
        try {
            test.func();
            std::cout << "[PASS] " << test.name << "\n";
            ++passed;
        } catch (const std::exception& ex) {
            std::cout << "[FAIL] " << test.name << " -- " << ex.what() << "\n";
        } catch (...) {
            std::cout << "[FAIL] " << test.name << " -- unknown exception\n";
        }
    }

    std::cout << "Passed " << passed << " / " << static_cast<int>(tests.size()) << " public tests\n";
    return passed == static_cast<int>(tests.size()) ? 0 : 1;
}
