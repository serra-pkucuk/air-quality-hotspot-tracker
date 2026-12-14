#include "utils/DataLoader.h"
#include "core/AlertManager.h"
#include <iostream>

int main(int argc, char** argv) {
    try {
        if (argc > 3) throw std::invalid_argument("Usage: main [input.json] [threshold]");
        const std::string input = argc > 1 ? argv[1] : "data/input_sample.json";
        const std::string arg = argc > 2 ? argv[2] : "100";
        size_t end;
        double threshold = std::stod(arg, &end);
        if (end != arg.size() || !std::isfinite(threshold) || threshold < 0)
            throw std::invalid_argument("Invalid threshold");
        SensorGraph graph;
        SensorHashMap sensors(graph);
        utils::DataLoader::load(input, sensors);
        auto hotspots = core::HotspotDetector::detectHotspots(graph, threshold);
        auto alerts = core::AlertManager::processHotspots(hotspots);
        std::cout << "Esik: " << threshold << "\nTespit edilen odak sayisi: " << alerts.size() << '\n';
        if (!alerts.empty()) {
            const auto& top = alerts.top();
            std::cout << "En yuksek oncelik: " << top.hotspotID << " | Skor: " << top.peak
                      << " | Oncelik: " << top.priority << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "Hata: " << e.what() << '\n';
        return 1;
    }
}
