#ifndef OOP_TILE_H
#define OOP_TILE_H


class Tile {
public:
    virtual ~Tile() = default;
    virtual bool isSolid() const = 0;
    virtual bool isDestructible() const = 0;
    virtual bool canPlaceTrigger() const = 0;
    virtual bool isExit() const { return false;}
    virtual char symbol() const = 0;

};

class Dirt : public Tile {
public:
    bool isSolid() const override {return true;}
    bool isDestructible() const override {return true;}
    bool canPlaceTrigger() const override {return true;}
    char symbol() const override {return '#';}
};

class Steel : public Tile {
public:
    bool isSolid() const override {return true;}
    bool isDestructible() const override {return false;}
    bool canPlaceTrigger() const override {return false;}
    char symbol() const override {return '=';}
};

class Air : public Tile {
public:
    bool isSolid() const override {return false;}
    bool isDestructible() const override {return false;}
    bool canPlaceTrigger() const override {return false;}
    char symbol() const override {return ' ';}
};

class Exit : public Tile{
public:
    bool isSolid() const override {return false;}
    bool isDestructible() const override {return false;}
    bool canPlaceTrigger() const override {return false;}
    char symbol() const override {return '0';}
    bool isExit() const override {return true;}
};


#endif //OOP_TILE_H