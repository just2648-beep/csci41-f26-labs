#include "GraphTraversalInt.hpp"

#include <algorithm>
#include <queue>
#include <stdexcept>

// ---- provided: do not change these four -----------------------------------

GraphTraversalInt::GraphTraversalInt(int vertexCount)
    : adj_(), edgeCount_(0) {
    if (vertexCount < 0) {
        throw std::invalid_argument("vertexCount cannot be negative");
    }
    adj_.resize(static_cast<std::size_t>(vertexCount));
}

int GraphTraversalInt::vertexCount() const {
    return static_cast<int>(adj_.size());
}

int GraphTraversalInt::edgeCount() const {
    return edgeCount_;
}

void GraphTraversalInt::validateVertex(int vertex) const {
    if (vertex < 0 || vertex >= vertexCount()) {
        throw std::out_of_range("vertex is out of range");
    }
}

// ---- yours ----------------------------------------------------------------

void GraphTraversalInt::addUndirectedEdge(int a, int b) {
    // TODO: Validate both vertices.
    // TODO: Ignore self-loops (a == b).
    // TODO: If the edge is new, put b into row a AND a into row b, each at
    //       its sorted position (one step of insertion sort), and count it.
    //       If it is already there, change nothing.
    (void)a;
    (void)b;
}

bool GraphTraversalInt::hasEdge(int a, int b) const {
    // TODO: Validate both vertices and return whether b is in row a.
    (void)a;
    (void)b;
    return false;
}

std::vector<int> GraphTraversalInt::neighbors(int vertex) const {
    // TODO: Validate vertex and return its row (already sorted).
    (void)vertex;
    return {};
}

std::vector<int> GraphTraversalInt::bfsOrder(int start) const {
    // TODO: Validate start. Breadth-first search with a std::queue<int> and a
    //       fresh visited array: mark a vertex when it ENTERS the queue.
    //       Return the vertices in the order they are visited.
    (void)start;
    return {};
}

bool GraphTraversalInt::pathExists(int start, int goal) const {
    // TODO: Validate both. Can a breadth-first search from start reach goal?
    //       A vertex always reaches itself.
    (void)start;
    (void)goal;
    return false;
}
