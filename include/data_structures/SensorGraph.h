#pragma once
#include <cmath>
#include <map>
#include <string>
#include <vector>
#include <stdexcept>

struct Sensor {
    std::string id;
    double x, y;
    int population;
    std::map<long long, double> readings;
    std::vector<size_t> neighbors;
};

struct SensorGraph {
    std::vector<Sensor> sensors;

    void connectSensorsWithinDistance(double distance) {
        if (distance < 0) throw std::invalid_argument("Negative distance");
        for (auto& s : sensors) s.neighbors.clear();
        for (size_t i = 0; i < sensors.size(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                auto& a = sensors[i];
                auto& b = sensors[j];
                if (std::hypot(a.x - b.x, a.y - b.y) <= distance) {
                    a.neighbors.push_back(j);
                    b.neighbors.push_back(i);
                }
            }
        }
    }
};
