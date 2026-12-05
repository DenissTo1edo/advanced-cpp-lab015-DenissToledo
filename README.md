# Lab 15 — Graphs and Graph Traversal

## Course
CS 20 — Advanced Programming with C++

## Objective
This lab introduces a simple graph data structure using an adjacency-list representation and emphasizes graph traversal, connectivity, and shortest-path reasoning.

## Required tasks
Students must implement:

- a graph with vertices and weighted edges;
- insertion and removal operations;
- membership queries and edge weight lookup;
- BFS and DFS traversal;
- path detection and shortest path computation;
- an analysis of traversal and graph complexity.

## Implementation status
The graph operations and traversals are implemented in `src/graph.cpp`.

## Graph representation
The graph stores one adjacency-list entry per vertex. This is memory efficient for sparse graphs because it stores vertices and their outgoing edges rather than a full V × V matrix.

## Complexity
- Vertex insertion and lookup: average O(1)
- Edge insertion/removal: average O(1) lookup plus O(degree(v)) adjacency-list search
- `bfs` and `dfs`: O(V + E)
- Path detection: O(V + E)
- Dijkstra-style shortest path: O(V² + E) in this implementation
- Space: O(V + E)

`bfs` explores neighbors level by level, while `dfs` explores one branch before backtracking. For weighted shortest paths, Dijkstra's algorithm uses edge weights; for unweighted reachability, `hasPath` only asks whether a route exists.
