#include "location_graph.h"
#include <iostream>
#include <algorithm>
#include <queue>

void LocationGraph::connect(const std::string& first, const std::string& second) {
    connections[first].push_back(second);
    connections[second].push_back(first);
}

bool LocationGraph::hasConnection(const std::string& first, const std::string& second) const {
    auto found = connections.find(first);
    if (found == connections.end()) return false;
    for (const auto& neighbor : found->second) {
        if (neighbor == second) return true;
    }
    return false;
}

void LocationGraph::displayRoute(const std::string& start, const std::string& destination) const {
    const auto path = shortestPath(start, destination);
    if (path.empty()) { std::cout << "No route found.\n"; return; }
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) std::cout << " -> ";
        std::cout << path[i];
    }
    std::cout << "\n";
}

std::vector<std::string> LocationGraph::shortestPath(const std::string& start, const std::string& destination) const {
    if (!connections.count(start) || !connections.count(destination)) return {};
    std::queue<std::string> pending;
    std::unordered_map<std::string, std::string> parent;
    pending.push(start);
    parent[start] = "";
    while (!pending.empty()) {
        std::string current = pending.front(); pending.pop();
        if (current == destination) break;
        for (const auto& next : connections.at(current)) {
            if (!parent.count(next)) { parent[next] = current; pending.push(next); }
        }
    }
    if (!parent.count(destination)) return {};
    std::vector<std::string> path;
    for (std::string current = destination; !current.empty(); current = parent[current]) path.push_back(current);
    std::reverse(path.begin(), path.end());
    return path;
}
