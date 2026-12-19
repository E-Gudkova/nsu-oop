#ifndef OOP_CONTROLLER_H
#define OOP_CONTROLLER_H

#include "../model/Trigger.h"

class Model;

class Controller {
public:
    Controller(int startX, int startY);

    void handleInput(Model& m);
    bool isRunning() const { return running; }

    int getCursorX() const { return cursorX; }
    int getCursorY() const { return cursorY; }
    TriggerType getSelectedTrigger() const { return selectedTrigger; }

    bool isNextLevelRequested() const { return nextLevelRequested; }
    void resetNextLevelRequest() { nextLevelRequested = false; }

private:
    int cursorX, cursorY;
    TriggerType selectedTrigger;
    bool running;
    bool nextLevelRequested = false;
};

#endif //OOP_CONTROLLER_H
