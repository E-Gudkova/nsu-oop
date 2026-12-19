#ifndef OOP_LEMMING_H
#define OOP_LEMMING_H
#include <memory>
#include "Role.h"

class Lemming{
public:
    int x, y;
    int dir;
    std::unique_ptr<Role> role;
    bool alive = true;
    int fallDist = 0;

    Lemming(int x, int y, int dir);
    Lemming(Lemming&&) = default;
    Lemming& operator=(Lemming&&) = default;
    Lemming(const Lemming&) = delete;
    Lemming& operator=(const Lemming&) = delete;
};
#endif //OOP_LEMMING_H
