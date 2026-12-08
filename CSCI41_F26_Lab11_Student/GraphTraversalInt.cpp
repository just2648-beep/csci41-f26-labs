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

std::vector<int> GraphTraversalInt::bfsOrder(int start) const {
    validateVertex(start);

    std::vector<int> result;
    std::vector<bool> visited(adj_.size(), false);
    std::queue<int> pending;

    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();

        result.push_back(current);

        for (int neighbor : adj_[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }

    return result;
}
