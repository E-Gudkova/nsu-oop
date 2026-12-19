#ifndef OOP_CLIMBER_H
#define OOP_CLIMBER_H

#include "Role.h"

class Climber : public Role {
public:
    void update(Lemming& l, Model& m) override;
    char symbol() const override { return '^'; }
};

#endif //OOP_CLIMBER_H