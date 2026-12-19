#ifndef OOP_VIEW_H
#define OOP_VIEW_H

#include "../model/Trigger.h"

class Model;

class View {
public:
    void draw(const Model& m, int cursorX, int cursorY, TriggerType currentTool, int levelNumber);
};

#endif //OOP_VIEW_H
