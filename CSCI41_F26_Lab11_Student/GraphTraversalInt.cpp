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
    validateVertex(a);
    validateVertex(b);

    if (a == b) {
        return;
    }

    if (std::binary_search(adj_[a].begin(), adj_[a].end(), b)) {
        return;
    }

    adj_[a].insert(
        std::lower_bound(adj_[a].begin(), adj_[a].end(), b),
        b
    );

    adj_[b].insert(
        std::lower_bound(adj_[b].begin(), adj_[b].end(), a),
        a
    );

    ++edgeCount_;
}

bool GraphTraversalInt::hasEdge(int a, int b) const {
    validateVertex(a);
    validateVertex(b);

    return std::binary_search(
        adj_[a].begin(),
        adj_[a].end(),
        b
    );
}

std::vector<int> GraphTraversalInt::neighbors(int vertex) const {
    validateVertex(vertex);
    return adj_[vertex];
}

std::vector<int> GraphTraversalInt::bfsOrder(int start) const {
    validateVertex(start);

    std::vector<int> result;
    std::vector<bool> visited(adj_.size(), false);
    std::queue<int> pending;

    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        const int current = pending.front();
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

bool GraphTraversalInt::pathExists(int start, int goal) const {
    validateVertex(start);
    validateVertex(goal);

    if (start == goal) {
        return true;
    }

    std::vector<bool> visited(adj_.size(), false);
    std::queue<int> pending;

    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        const int current = pending.front();
        pending.pop();

        for (int neighbor : adj_[current]) {
            if (neighbor == goal) {
                return true;
            }

            if (!visited[neighbor]) {
                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }

    return false;
}
