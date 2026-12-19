#ifndef OOP_LEVEL_H
#define OOP_LEVEL_H

#include <string>
#include <vector>

struct Level {
    int width;
    int height;
    int requiredToSave;
    int totalLemmings;
    int spawnDelay;
    int spawnX, spawnY;
    std::vector<std::string> map;
};

#endif //OOP_LEVEL_H