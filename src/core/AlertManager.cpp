#include "core/AlertManager.h"

namespace core {
AlertPriorityQueue AlertManager::processHotspots(const std::vector<Hotspot>& hotspots) {
    AlertPriorityQueue alerts;
    for (const auto& region : hotspots) {
        long double priority = region.peak * 2.0L + region.affectedPopulation
                             + region.durationMinutes / 10;
        if (region.rising) priority *= 1.5L;
        alerts.push({region.id, region.peak, priority});
    }
    return alerts;
}
}
