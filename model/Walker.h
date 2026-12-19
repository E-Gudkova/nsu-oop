#ifndef OOP_WALKER_H
#define OOP_WALKER_H
#include "Role.h"

class Walker : public Role{
public:
	void update(Lemming& l, Model& m) override;
	char symbol() const override { return '>'; }
};
#endif //OOP_WALKER_H
