// PROVIDED - DO NOT EDIT.
// This header is reinstalled from the instructor's copy before grading, so
// a change here cannot change what is graded; it can only stop your
// GraphTraversalInt.cpp from compiling against the real one. If you want a
// helper function, write it in GraphTraversalInt.cpp (a static function that
// takes the adjacency list as a const reference works well).

#ifndef GRAPH_TRAVERSAL_INT_HPP
#define GRAPH_TRAVERSAL_INT_HPP

#include <vector>

class GraphTraversalInt {
public:
    explicit GraphTraversalInt(int vertexCount);

    int vertexCount() const;
    int edgeCount() const;

    void addUndirectedEdge(int a, int b);
    bool hasEdge(int a, int b) const;
    std::vector<int> neighbors(int vertex) const;

    std::vector<int> bfsOrder(int start) const;
    bool pathExists(int start, int goal) const;

private:
    std::vector<std::vector<int>> adj_;   // adj_[v] holds v's neighbours, sorted
    int edgeCount_;

    void validateVertex(int vertex) const;
};

#endif
