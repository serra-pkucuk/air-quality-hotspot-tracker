#pragma once
#include <queue>
#include <string>

struct Alert {
    std::string hotspotID;
    double peak;
    long double priority;
    bool operator<(const Alert& other) const {
        if (priority == other.priority) return hotspotID > other.hotspotID;
        return priority < other.priority;
    }
};
using AlertPriorityQueue = std::priority_queue<Alert>;
