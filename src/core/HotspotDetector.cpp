#include "core/HotspotDetector.h"
#include <algorithm>
#include <queue>

namespace core {
std::vector<Hotspot> HotspotDetector::detectHotspots(const SensorGraph& graph, double threshold) {
    const auto& sensors = graph.sensors;
    std::vector<bool> active;
    for (const auto& s : sensors)
        active.push_back(!s.readings.empty() && s.readings.rbegin()->second > threshold);

    std::vector<Hotspot> result;
    for (size_t i = 0; i < sensors.size(); ++i) {
        if (!active[i]) continue;
        Hotspot region;
        std::queue<size_t> pending;
        pending.push(i);
        active[i] = false;
        while (!pending.empty()) {
            const auto& s = sensors[pending.front()];
            pending.pop();
            if (!region.id.empty()) region.id += "+";
            region.id += s.id;
            region.affectedPopulation += s.population;
            const auto latest = s.readings.rbegin();
            region.peak = std::max(region.peak, latest->second);
            if (s.readings.size() > 1 && latest->second > std::next(latest)->second)
                region.rising = true;
            for (auto it = latest; it != s.readings.rend() && it->second > threshold; ++it)
                region.durationMinutes = std::max(region.durationMinutes, latest->first - it->first);
            for (auto j : s.neighbors) {
                if (!active[j]) continue;
                active[j] = false;
                pending.push(j);
            }
        }
        result.push_back(region);
    }
    return result;
}
}
