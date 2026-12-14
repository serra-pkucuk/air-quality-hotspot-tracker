#pragma once
#include "data_structures/SensorGraph.h"

namespace core {
struct Hotspot {
    std::string id;
    double peak = 0;
    long long affectedPopulation = 0;
    long long durationMinutes = 0;
    bool rising = false;
};

class HotspotDetector {
public:
    static std::vector<Hotspot> detectHotspots(const SensorGraph& graph, double threshold);
};
}
