#ifndef OOP_GAME_FLOATER_H
#define OOP_GAME_FLOATER_H
#include "Walker.h"

class Floater : public Walker {
public:
    bool survivesFall() const override { return true; }
    char symbol() const override { return '^'; }
};

#endif //OOP_GAME_FLOATER_H
