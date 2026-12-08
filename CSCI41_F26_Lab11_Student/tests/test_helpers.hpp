#ifndef GRAPH_TEST_HELPERS_HPP
#define GRAPH_TEST_HELPERS_HPP

#include "GraphTraversalInt.hpp"
#include "test_framework.hpp"

#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

inline std::string vectorToString(const std::vector<int>& values) {
    std::ostringstream out;
    out << "{";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << values[i];
    }
    out << "}";
    return out.str();
}

inline void expectVectorEq(const std::vector<int>& actual,
                           const std::vector<int>& expected,
                           const std::string& message) {
    if (actual != expected) {
        std::ostringstream out;
        out << message << " expected " << vectorToString(expected)
            << " but got " << vectorToString(actual);
        fail(out.str());
    }
}

inline void expectThrowsOutOfRange(const std::function<void()>& func,
                                   const std::string& message) {
    try {
        func();
    } catch (const std::out_of_range&) {
        return;
    } catch (const std::exception& ex) {
        fail(message + " threw the wrong exception type: " + ex.what());
    }
    fail(message + " did not throw");
}

inline GraphTraversalInt makeLectureGraph() {
    GraphTraversalInt graph(6);
    graph.addUndirectedEdge(0, 2);
    graph.addUndirectedEdge(0, 4);
    graph.addUndirectedEdge(2, 1);
    graph.addUndirectedEdge(2, 3);
    graph.addUndirectedEdge(2, 5);
    graph.addUndirectedEdge(4, 5);
    graph.addUndirectedEdge(1, 5);
    graph.addUndirectedEdge(3, 5);
    return graph;
}

#endif
