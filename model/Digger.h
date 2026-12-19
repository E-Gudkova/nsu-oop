#ifndef OOP_DIGGER_H
#define OOP_DIGGER_H

#include "Role.h"

class Digger : public Role {
public:
    void update(Lemming& l, Model& m) override;
    char symbol() const override { return 'd'; }
    bool survivesFall() const override { return false; }
};

#endif //OOP_DIGGER_H
