#include "LevelLoader.h"
#include <fstream>
#include <stdexcept>
#include <sstream>

Level LevelLoader::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open level file: " + filename);
    }

    Level level;
    std::string line;

    std::getline(file, line);
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
    std::istringstream iss1(line);
    iss1 >> level.requiredToSave >> level.totalLemmings >> level.spawnDelay;

    std::getline(file, line);
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
    std::istringstream iss2(line);
    iss2 >> level.spawnX >> level.spawnY;

    level.map.clear();
    while (std::getline(file, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
            line.pop_back();
        }
        level.map.push_back(line);
    }

    level.height = static_cast<int>(level.map.size());

    level.width = 0;
    for (const auto& row : level.map) {
        if (static_cast<int>(row.size()) > level.width) {
            level.width = static_cast<int>(row.size());
        }
    }

    if (level.width == 0) level.width = 15;
    if (level.height == 0) level.height = 8;

    for (auto& row : level.map) {
        if (static_cast<int>(row.size()) < level.width) {
            row.append(level.width - row.size(), ' ');
        }
    }

    return level;
}