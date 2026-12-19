#include "Digger.h"
#include "Lemming.h"
#include "Model.h"

void Digger::update(Lemming& l, Model& m) {
    if (!l.alive) return;

    //под леммингом земля?
    const Tile& below = m.tileAt(l.x, l.y + 1);
    if (below.isSolid() && below.isDestructible()) {
        //копаем
        m.setTile(l.x, l.y + 1, std::make_unique<Air>());
        l.y++; //падаем на клетку ниже
        l.fallDist = 0;
    } else if (!below.isSolid()) {
        //воздух->падаем как обычно
        l.y++;
        l.fallDist++;
        if (l.fallDist > 2 && !survivesFall()) {
            l.alive = false;
        }
    } else {
        l.fallDist = 0;
    }
}
