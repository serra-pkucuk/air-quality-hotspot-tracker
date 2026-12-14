#pragma once
#include "data_structures/SensorHashMap.h"

namespace utils {
class DataLoader {
public:
    static void load(const std::string& path, SensorHashMap& sensors);
};
}
