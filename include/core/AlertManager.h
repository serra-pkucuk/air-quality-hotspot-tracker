#pragma once
#include "data_structures/AlertQueue.h"
#include "core/HotspotDetector.h"

namespace core {
class AlertManager {
public:
    static AlertPriorityQueue processHotspots(const std::vector<Hotspot>& hotspots);
};
}
