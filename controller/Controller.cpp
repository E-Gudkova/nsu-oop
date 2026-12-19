#include "Controller.h"
#include "../model/Model.h"
#include <conio.h>
#include <thread>
#include <chrono>

Controller::Controller(int startX, int startY)
        : cursorX(startX), cursorY(startY),
          selectedTrigger(TriggerType::Umbrella), running(true) {}

void Controller::handleInput(Model& m) {
    if (!_kbhit()) return;

    char ch = _getch();

    if (ch == 0 || ch == -32) {
        char arrow = _getch();
        switch (arrow) {
            case 72: if (cursorY > 0) cursorY--; break;       // вверх
            case 80: if (cursorY < m.H() - 1) cursorY++; break; // вниз
            case 75: if (cursorX > 0) cursorX--; break;       // влево
            case 77: if (cursorX < m.W() - 1) cursorX++; break; // вправо
        }
        return;
    }

    switch (ch) {
        case 'a': case 'A':
            selectedTrigger = TriggerType::Umbrella;
            break;
        case 's': case 'S':
            selectedTrigger = TriggerType::Shovel;
            break;
        case 'd': case 'D':
            selectedTrigger = TriggerType::Climber;
            break;
        case 'n': case 'N':
            nextLevelRequested = true;
            break;
        case ' ':
            m.placeTrigger(cursorX, cursorY, selectedTrigger);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            break;
        case 'q': case 'Q':
            running = false;
            break;
        default:
            break;
    }
}