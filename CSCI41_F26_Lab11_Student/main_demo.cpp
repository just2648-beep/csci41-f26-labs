#include "GraphTraversalInt.hpp"

#include <iostream>
#include <vector>

static void printVector(const std::vector<int>& values) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << values[i];
    }
    std::cout << "\n";
}

int main() {
    // The six-vertex graph the public tests call the lecture graph, plus a
    // vertex 6 with no edges at all.
    GraphTraversalInt graph(7);
    graph.addUndirectedEdge(0, 2);
    graph.addUndirectedEdge(0, 4);
    graph.addUndirectedEdge(2, 1);
    graph.addUndirectedEdge(2, 3);
    graph.addUndirectedEdge(2, 5);
    graph.addUndirectedEdge(4, 5);
    graph.addUndirectedEdge(1, 5);
    graph.addUndirectedEdge(3, 5);

    std::cout << "edges: " << graph.edgeCount() << "\n";
    for (int v = 0; v < graph.vertexCount(); ++v) {
        std::cout << "  row " << v << ": ";
        printVector(graph.neighbors(v));
    }

    std::cout << "BFS order from 0:\n";
    printVector(graph.bfsOrder(0));

    std::cout << "path from 0 to 3? " << (graph.pathExists(0, 3) ? "yes" : "no") << "\n";
    std::cout << "path from 0 to 6? " << (graph.pathExists(0, 6) ? "yes" : "no") << "\n";
    return 0;
}
