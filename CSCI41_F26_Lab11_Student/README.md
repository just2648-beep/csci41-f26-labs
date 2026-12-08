CSCI 41 - Lab 11 - Graphs and Breadth-First Search

Released: Monday, November 30
Lab session: Tuesday, December 1 or Thursday, December 3 (your assigned section)
Due: Monday, December 7
Points: 100

Goal
Implement GraphTraversalInt, an undirected graph stored as an adjacency list,
and use breadth-first search to list the vertices reachable from a start
vertex and to decide whether a path exists between two vertices.

You implement
- addUndirectedEdge(a, b)
- hasEdge(a, b)
- neighbors(vertex)
- bfsOrder(start)
- pathExists(start, goal)
The constructor, vertexCount(), edgeCount() and validateVertex() are given.

Behavior requirements
- Vertices are 0 through vertexCount() - 1. Any other vertex number throws
  std::out_of_range: call validateVertex() on each vertex argument.
- The graph is undirected: adding {a, b} puts b in row a and a in row b.
- No duplicate edges. Adding an existing edge, in either order, changes
  nothing and does not change edgeCount().
- No self-loops. addUndirectedEdge(a, a) is ignored.
- Each row stays in increasing order. Insert each new neighbor in its sorted
  position.
- bfsOrder() visits neighbors in increasing order and marks a vertex when it
  is added to the queue.
- pathExists(v, v) is true.
- Each call uses its own visited array.
- Do not use std::set or std::map in place of the adjacency list.

Where to code
Edit only GraphTraversalInt.cpp. Do not change GraphTraversalInt.hpp, the
tests, main_demo.cpp or CMakeLists.txt. The grader replaces the header with
the original before building. Put any helper function in
GraphTraversalInt.cpp as a static function.

Build and run
  cmake -S . -B build
  cmake --build build
  ./build/lab11_tests
  ./build/lab11

In CLion, open the whole folder and run the lab11_tests target.

Grading
- Public tests: 10 tests, 5 points each
- Private tests: 10 tests, 5 points each
- A test that crashes or runs longer than 3 seconds counts as failed.
- A submission that does not compile receives 0.

See the handout for the getting-started steps and common problems.
