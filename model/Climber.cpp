#include "Climber.h"
#include "Lemming.h"
#include "Model.h"
#include "Walker.h"

void Climber::update(Lemming& l, Model& m) {
    if (!l.alive) return;

    if (l.y <= 0){
        l.role = std::make_unique<Walker>();
        int nextX = l.x + l.dir;
        if (nextX >= 0 && nextX < m.W() && !m.tileAt(nextX, l.y).isSolid()) {
            l.x = nextX;
        }
        return;
    }
    //проверяем есть ли стена в направлении движения
    int nextX = l.x + l.dir;

    if (nextX < 0 || nextX >= m.W()){
        l.dir = -l.dir;
        l.role = std::make_unique<Walker>();
        return;
    }
    const Tile& wall = m.tileAt(nextX, l.y);

    if (wall.isSolid()) {
        //стена->поднимаемся по диагонали
        const Tile& above = m.tileAt(nextX, l.y - 1);
        if (!above.isSolid()) {
            //воздух->по диагонали
            l.x = nextX;
            l.y--;
        } else {
            //стена или потолок->Walker
            l.role = std::make_unique<Walker>();
        }
    } else {
        //cтены нет->Walker
        l.role = std::make_unique<Walker>();
    }
}