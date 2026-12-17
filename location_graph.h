#ifndef LOCATION_GRAPH_H
#define LOCATION_GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>

class LocationGraph {
    std::unordered_map<std::string, std::vector<std::string>> connections;

public:
    void connect(const std::string& first, const std::string& second);
    bool hasConnection(const std::string& first, const std::string& second) const;
    void displayRoute(const std::string& start, const std::string& destination) const;
    std::vector<std::string> shortestPath(const std::string& start, const std::string& destination) const;
};

#endif
