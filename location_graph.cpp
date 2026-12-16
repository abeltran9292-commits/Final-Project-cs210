#include "location_graph.h"
#include <iostream>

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
    if (hasConnection(start, destination)) {
        std::cout << start << " -> " << destination << "\n";
    } else {
        std::cout << "Route search will be implemented in the next milestone.\n";
    }
}
