#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>

// The graph is directed. adjacency_[from][to] holds the weight of edge from->to.
Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.try_emplace(vertex).second;
}

// Missing endpoints are added. Duplicate edges are rejected.
bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (containsEdge(from, to)) {
        return false;
    }
    addVertex(from);
    addVertex(to);
    adjacency_[from][to] = weight;
    return true;
}

// Removes the vertex along with every edge going into or out of it.
bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.erase(vertex) == 0) {
        return false;
    }
    for (auto& [from, neighbors] : adjacency_) {
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    auto entry = adjacency_.find(from);
    return entry != adjacency_.end() && entry->second.erase(to) > 0;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.count(vertex) > 0;
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    auto entry = adjacency_.find(from);
    return entry != adjacency_.end() && entry->second.count(to) > 0;
}

// Sorted so that traversal order is predictable.
std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    auto entry = adjacency_.find(vertex);
    if (entry != adjacency_.end()) {
        for (const auto& [to, _] : entry->second) {
            result.push_back(to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

// Returns 0 when the edge does not exist.
int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (!containsEdge(from, to)) {
        return 0;
    }
    return adjacency_.at(from).at(to);
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    std::size_t count = 0;
    for (const auto& [from, neighbors] : adjacency_) {
        count += neighbors.count(vertex);
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    auto entry = adjacency_.find(vertex);
    return entry == adjacency_.end() ? 0 : entry->second.size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

// Visits vertices level by level using a queue.
std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> order;
    if (!containsVertex(start)) {
        return order;
    }
    std::queue<Vertex> pending;
    std::unordered_set<Vertex> visited{start};
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        order.push_back(current);
        for (const auto& next : neighbors(current)) {
            if (visited.insert(next).second) {
                pending.push(next);
            }
        }
    }
    return order;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }
    std::unordered_map<Vertex, bool> visited;
    return dfsVisit(start, visited);
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    std::vector<Vertex> reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

// Dijkstra's algorithm: lowest total weight, assuming no negative weights.
// Returns an empty vector when there is no path.
std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }
    using Entry = std::pair<long long, Vertex>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    std::unordered_map<Vertex, long long> distance{{from, 0}};
    std::unordered_map<Vertex, Vertex> previous;
    std::unordered_set<Vertex> done;
    pending.push({0, from});

    while (!pending.empty()) {
        Vertex current = pending.top().second;
        pending.pop();
        if (!done.insert(current).second) {
            continue;
        }
        if (current == to) {
            break;
        }
        for (const auto& [next, cost] : adjacency_.at(current)) {
            long long candidate = distance[current] + cost;
            if (done.count(next) == 0 && (distance.count(next) == 0 || candidate < distance[next])) {
                distance[next] = candidate;
                previous[next] = current;
                pending.push({candidate, next});
            }
        }
    }

    if (done.count(to) == 0) {
        return {};
    }
    // Walk backwards from the destination, then reverse.
    std::vector<Vertex> path{to};
    while (path.back() != from) {
        path.push_back(previous.at(path.back()));
    }
    std::reverse(path.begin(), path.end());
    return path;
}

// Kosaraju's algorithm: take vertices by decreasing finish time and search the
// reversed graph. Each search finds exactly one strongly connected component.
std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    std::vector<std::vector<Vertex>> components;
    Graph reversed = transpose();
    std::unordered_map<Vertex, bool> visited;
    for (const auto& vertex : topologicalOrder()) {
        if (!visited[vertex]) {
            components.push_back(reversed.dfsVisit(vertex, visited));
        }
    }
    return components;
}

// An empty graph is treated as strongly connected.
bool Graph::isStronglyConnected() const {
    return stronglyConnectedComponents().size() <= 1;
}

// Recursive depth-first search returning newly visited vertices in preorder.
std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    visited[vertex] = true;
    std::vector<Vertex> order{vertex};
    for (const auto& next : neighbors(vertex)) {
        if (!visited[next]) {
            std::vector<Vertex> branch = dfsVisit(next, visited);
            order.insert(order.end(), branch.begin(), branch.end());
        }
    }
    return order;
}

// Vertices ordered by decreasing DFS finish time. This is a true topological
// order only when the graph has no cycles.
std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    std::vector<Vertex> order;
    std::unordered_set<Vertex> visited;
    std::function<void(const Vertex&)> visit = [&](const Vertex& vertex) {
        if (!visited.insert(vertex).second) {
            return;
        }
        for (const auto& next : neighbors(vertex)) {
            visit(next);
        }
        order.push_back(vertex);
    };

    for (const auto& vertex : vertices()) {
        visit(vertex);
    }
    std::reverse(order.begin(), order.end());
    return order;
}

// A copy of the graph with every edge reversed.
Graph Graph::transpose() const {
    Graph reversed;
    for (const auto& [from, neighbors] : adjacency_) {
        reversed.addVertex(from);
        for (const auto& [to, cost] : neighbors) {
            reversed.addEdge(to, from, cost);
        }
    }
    return reversed;
}
