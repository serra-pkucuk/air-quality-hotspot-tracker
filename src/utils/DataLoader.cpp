#include "utils/DataLoader.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <nlohmann/json.hpp>

static long long parseMinute(const std::string& timestamp) {
    std::tm t{};
    std::istringstream input(timestamp);
    const char* format = "%Y-%m-%dT%H:%M";
    input >> std::get_time(&t, format);
    if (input.fail()) throw std::invalid_argument("Invalid timestamp: " + timestamp);
    const auto seconds = timegm(&t);
    std::ostringstream normalized;
    normalized << std::put_time(&t, format);
    if (normalized.str() != timestamp)
        throw std::invalid_argument("Invalid timestamp: " + timestamp);
    return seconds / 60;
}

void utils::DataLoader::load(const std::string& path, SensorHashMap& sensors) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open " + path);
    const auto data = nlohmann::json::parse(file);
    if (!data.at("sensors").is_array() || !data.at("readings").is_array())
        throw std::invalid_argument("Expected sensors and readings arrays");
    for (const auto& item : data.at("sensors")) {
        double population = item.value("population_nearby", 0.0);
        if (population < 0 || population > std::numeric_limits<int>::max() ||
            std::trunc(population) != population)
            throw std::invalid_argument("Invalid population");
        sensors.insert(item.at("id").get<std::string>(), item.at("x").get<double>(),
                       item.at("y").get<double>(), static_cast<int>(population));
    }
    if (data.contains("adjacency_distance"))
        sensors.network().connectSensorsWithinDistance(data.at("adjacency_distance").get<double>());
    for (const auto& item : data.at("readings")) {
        double score = -1;
        for (auto key : {"pm25", "ozone", "no2"}) {
            if (!item.contains(key)) continue;
            double value = item.at(key).get<double>();
            if (value < 0) throw std::invalid_argument("Negative reading");
            score = std::max(score, value);
        }
        if (score < 0) throw std::invalid_argument("Missing reading");
        sensors.addReading(item.at("sensor").get<std::string>(),
                           parseMinute(item.at("timestamp").get<std::string>()), score);
    }
}
