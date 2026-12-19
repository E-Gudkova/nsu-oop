#ifndef OOP_LEVELLOADER_H
#define OOP_LEVELLOADER_H

#include "Level.h"

class LevelLoader {
public:
    static Level load(const std::string& filename);
};

#endif //OOP_LEVELLOADER_H