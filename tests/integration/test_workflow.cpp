#include "utils/DataLoader.h"
#include "core/AlertManager.h"
#include <cassert>
#include <iostream>

int main() {
    SensorGraph graph;
    SensorHashMap sensors(graph);
    utils::DataLoader::load("data/input_sample.json", sensors);
    using core::HotspotDetector;
    using core::AlertManager;
    auto regions = HotspotDetector::detectHotspots(graph, 100);
    assert(regions.size() == 1);
    assert(regions.front().id == "S1+S2");
    assert(regions.front().affectedPopulation == 8000);
    auto alerts = AlertManager::processHotspots(regions);
    assert(alerts.size() == 1 && alerts.top().priority == 8320);
    assert(HotspotDetector::detectHotspots(graph, 160).empty());
    assert(HotspotDetector::detectHotspots(graph, 155).front().id == "S2");
    alerts = AlertManager::processHotspots(HotspotDetector::detectHotspots(graph, 5));
    assert(alerts.size() == 2 && alerts.top().hotspotID == "S1+S2+S3");
    alerts.pop();
    assert(alerts.top().hotspotID == "S4");

    SensorGraph chain;
    SensorHashMap index(chain);
    for (int i = 0; i < 3; ++i) {
        auto id = std::to_string(i);
        index.insert(id, i, 0, 1);
        index.addReading(id, 30, 80);
        index.addReading(id, 10, 60);
    }
    chain.connectSensorsWithinDistance(1);
    regions = HotspotDetector::detectHotspots(chain, 50);
    assert(regions.size() == 1 && regions.front().durationMinutes == 20);
    assert(regions.front().rising && regions.front().affectedPopulation == 3);
    index.addReading("1", 40, 10);
    assert(HotspotDetector::detectHotspots(chain, 50).size() == 2);
    try {
        index.addReading("missing", 0, 1);
        return 1;
    } catch (const std::invalid_argument&) {}
    std::cout << "Workflow tests passed\n";
}
