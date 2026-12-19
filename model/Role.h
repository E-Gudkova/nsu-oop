#ifndef OOP_ROLE_H
#define OOP_ROLE_H

class Lemming;
class Model;

class Role{
public:
    virtual ~Role() = default;
    virtual bool isBlocker() const {return false;}
    virtual void update(Lemming& l, Model& m) = 0;
    virtual char symbol() const = 0;
    virtual bool survivesFall() const {return false;}
};
#endif //OOP_ROLE_H