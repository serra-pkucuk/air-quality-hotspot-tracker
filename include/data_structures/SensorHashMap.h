#pragma once
#include <unordered_map>
#include "SensorGraph.h"

class SensorHashMap {
    SensorGraph& graph;
    std::unordered_map<std::string, size_t> index;
public:
    explicit SensorHashMap(SensorGraph& g) : graph(g) {}

    void insert(const std::string& id, double x, double y, int population) {
        if (id.empty() || population < 0 || !index.emplace(id, graph.sensors.size()).second)
            throw std::invalid_argument("Invalid or duplicate sensor: " + id);
        graph.sensors.push_back({id, x, y, population, {}, {}});
    }

    void addReading(const std::string& id, long long minute, double score) {
        auto it = index.find(id);
        if (it == index.end()) throw std::invalid_argument("Unknown sensor: " + id);
        auto& readings = graph.sensors.at(it->second).readings;
        if (!readings.emplace(minute, score).second)
            throw std::invalid_argument("Duplicate timestamp for " + id);
    }

    SensorGraph& network() { return graph; }
};
