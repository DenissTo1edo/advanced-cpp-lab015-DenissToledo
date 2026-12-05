#include "project/graph.h"

#include <algorithm>
#include <limits>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>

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
    if (containsVertex(vertex)) {
        return false;
    }
    adjacency_[vertex] = {};
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    auto& neighbors = adjacency_.at(from);
    if (std::find(neighbors.begin(), neighbors.end(), to) != neighbors.end()) {
        return false;
    }

    neighbors.push_back(to);
    weights_[{from, to}] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }

    for (auto& [other, neighbors] : adjacency_) {
        neighbors.erase(
            std::remove(neighbors.begin(), neighbors.end(), vertex),
            neighbors.end());
        for (auto it = weights_.begin(); it != weights_.end();) {
            if (it->first.first == other && it->first.second == vertex) {
                it = weights_.erase(it);
            } else {
                ++it;
            }
        }
    }

    adjacency_.erase(vertex);
    for (auto it = weights_.begin(); it != weights_.end();) {
        if (it->first.first == vertex || it->first.second == vertex) {
            it = weights_.erase(it);
        } else {
            ++it;
        }
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    auto& neighbors = adjacency_.at(from);
    auto it = std::find(neighbors.begin(), neighbors.end(), to);
    if (it == neighbors.end()) {
        return false;
    }

    neighbors.erase(it);
    weights_.erase({from, to});
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    auto it = adjacency_.find(from);
    if (it == adjacency_.end()) {
        return false;
    }
    return std::find(it->second.begin(), it->second.end(), to) != it->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end()) {
        return {};
    }
    return it->second;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (!containsEdge(from, to)) {
        return 0;
    }
    return weights_.at({from, to});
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
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;

    visited.insert(start);
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        result.push_back(current);

        for (const auto& neighbor : adjacency_.at(current)) {
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> pending;
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.top();
        pending.pop();

        if (visited.insert(current).second) {
            result.push_back(current);
            const auto& neighbors = adjacency_.at(current);
            for (auto it = neighbors.rbegin(); it != neighbors.rend(); ++it) {
                if (visited.find(*it) == visited.end()) {
                    pending.push(*it);
                }
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }
    if (from == to) {
        return true;
    }

    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;
    pending.push(from);
    visited.insert(from);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        for (const auto& neighbor : adjacency_.at(current)) {
            if (neighbor == to) {
                return true;
            }
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }
    if (from == to) {
        return {from};
    }

    std::unordered_map<Vertex, int> distance;
    std::unordered_map<Vertex, Vertex> previous;
    std::unordered_set<Vertex> finalized;

    for (const auto& [vertex, _] : adjacency_) {
        distance[vertex] = std::numeric_limits<int>::max();
    }
    distance[from] = 0;

    for (std::size_t i = 0; i < adjacency_.size(); ++i) {
        Vertex current;
        int smallest = std::numeric_limits<int>::max();
        bool found = false;

        for (const auto& [vertex, dist] : distance) {
            if (finalized.find(vertex) == finalized.end() && dist < smallest) {
                smallest = dist;
                current = vertex;
                found = true;
            }
        }

        if (!found) {
            break;
        }
        finalized.insert(current);

        if (current == to) {
            break;
        }

        for (const auto& neighbor : adjacency_.at(current)) {
            int candidate = smallest + weights_.at({current, neighbor});
            if (candidate < distance[neighbor]) {
                distance[neighbor] = candidate;
                previous[neighbor] = current;
            }
        }
    }

    if (distance[to] == std::numeric_limits<int>::max()) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex current = to;;) {
        path.push_back(current);
        if (current == from) {
            break;
        }
        auto it = previous.find(current);
        if (it == previous.end()) {
            return {};
        }
        current = it->second;
    }
    std::reverse(path.begin(), path.end());
    return path;
}
