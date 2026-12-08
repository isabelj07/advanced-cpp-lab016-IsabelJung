# Advanced Graph Algorithms Lab

## Core concepts
This assignment focuses on directed graphs, traversal methods, and strongly connected components.

### Required methods
Students should implement:
- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- inDegree
- outDegree
- bfs
- dfs
- hasPath
- shortestPath
- stronglyConnectedComponents
- isStronglyConnected

## Analysis questions
Explain:
- the difference between BFS and DFS;
- why SCC detection is useful in dependency graphs and social networks;
- how adjacency maps improve lookup and update operations;
- the complexity of traversal and SCC computation;
- how shortest-path algorithms differ from simple reachability checks.

## Writing prompt
Describe when a directed graph is more suitable than an undirected graph, and explain how SCCs reveal the structure of strongly connected regions in a network.

## Analysis

This directed graph stores an adjacency map, a hash map from each vertex to another hash map of its outgoing neighbors and their weights, so adding a vertex or edge, checking an edge, reading a weight, removing an edge, and finding out-degree are O(1) on average without scanning a neighbor list, while removeVertex and inDegree are O(V) on average because they check every vertex for an incoming edge, and the whole structure takes O(V + E) space. BFS uses a queue and visits vertices level by level, so it finds routes with the fewest edges, while DFS follows one path as deeply as possible before backtracking and exposes finishing order, which is what makes it useful for cycle detection and strongly connected components. Both visit each vertex and edge once, which is normally O(V + E), but this implementation sorts each vertex's neighbors to give a predictable order, so its traversals are O(V + E log V), and the recursive dfsVisit also copies each branch's result into its parent, which can add up to O(V^2) on a long chain and uses recursion depth up to O(V). A reachability check such as hasPath only asks whether any route exists, so one BFS is enough, whereas shortestPath must minimize total weight, so it uses Dijkstra's algorithm with a priority queue in O((V + E) log V) time and records predecessors to rebuild the route, and it assumes there are no negative weights. Strongly connected components are found with Kosaraju's algorithm: a first DFS orders the vertices by finishing time, the graph is transposed by reversing every edge, and a second round of DFS on the transposed graph in decreasing finishing order collects one component per search. With standard traversals this takes O(V + E) time and space, and in this implementation the sorting and result copying described above make it O(V log V + E log V) for typical shapes and up to O(V^2) more for very deep ones; isStronglyConnected simply checks that there is at most one component, so an empty graph counts as strongly connected. A directed graph is more suitable than an undirected one when a relationship only goes one way, such as one-way streets, web links, course prerequisites, package dependencies, or following someone on social media. A strongly connected component is a largest group of vertices in which every vertex can reach every other, so in a dependency graph a component with more than one member reveals a circular dependency, and in a social network it reveals a group where information can travel from any member to any other. Collapsing each component into a single vertex always leaves an acyclic graph, which shows the overall structure of the network and the direction that influence or dependencies flow between its tightly connected regions.
