#include "Walker.h"
#include "Lemming.h"
#include "Model.h"

void Walker::update(Lemming& l, Model& m) {
    if (!l.alive) return;

    //проверяем есть ли земля под нами
    const Tile& below = m.tileAt(l.x, l.y + 1);

    if (!below.isSolid()) {
        //падение
        l.y++;
        l.fallDist++;

        if (l.fallDist > 3 && !l.role->survivesFall()) {
            l.alive = false; //разбился
        }
        return;
    }

    //на земле
    l.fallDist = 0;

    //если был Floater, делаем Walker
    if (l.role->survivesFall()) {
        l.role = std::make_unique<Walker>();
    }

    int nextX = l.x + l.dir;
    if (nextX < 0 || nextX >= m.W()) {
        l.dir = -l.dir;
        return;
    }
    const Tile& nextTile = m.tileAt(nextX, l.y);

    if (nextTile.isSolid()) {
        l.dir = -l.dir;
    } else {
        l.x = nextX;
    }
}