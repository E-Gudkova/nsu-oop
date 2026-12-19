#include "Lemming.h"
#include "Walker.h"

Lemming::Lemming(int x, int y, int dir) : x(x), y(y), dir(dir) {
    role = std::make_unique<Walker>();
}