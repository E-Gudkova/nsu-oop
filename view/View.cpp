#include "View.h"
#include "../model/Model.h"
#include <iostream>

void View::draw(const Model& m, int cursorX, int cursorY, TriggerType currentTool, int levelNumber) {
    std::cout << "\x1b[H";

    for (int y = 0; y < m.H(); ++y) {
        for (int x = 0; x < m.W(); ++x) {
            char c = m.tileAt(x, y).symbol();

            //триггер
            const Trigger* trig = m.triggerAt(x, y);
            if (trig) {
                c = trig->symbol();
            }

            //лемминг
            for (const auto& l : m.getLemmings()) {
                if (l.alive && l.x == x && l.y == y) {
                    if (l.role->survivesFall()){
                        c = '^';
                    } else{
                        c = (l.dir > 0) ? '>' : '<';
                    }
                    break;
                }
            }

            //курсор
            if (x == cursorX && y == cursorY) {
                c = '@';
            }

            std::cout << c;
        }
        std::cout << '\n';
    }

    std::cout << "\n=== Level " << levelNumber << " ===\n";

    std::string toolName = "UNKNOWN";
    if (currentTool == TriggerType::Umbrella) toolName = "UMBRELLA [A]";
    else if (currentTool == TriggerType::Shovel) toolName = "SHOVEL [S]";
    else if (currentTool == TriggerType::Climber) toolName = "CLIMBER [D]";
    std::cout << "\nCurrent Tool: " << toolName << "               \n";
    std::cout << "Umbrella - A | Shovel - S | Climber - D          \n";
    std::cout << "Space = Place| Q = Quit   | Next Level = N       \n";


    if (m.getRequiredToSave() > 0) {
        std::cout << "Saved: " << m.getSavedCount() << " / " << m.getRequiredToSave() << "        \n";
    }
    if (m.isGameWon()) {
        std::cout << "*** YOU WIN! Press Q to exit or N to the next level ***             \n";
    } else if (m.isGameLost()) {
        std::cout << "*** GAME OVER! Press Q to exit ***                                  \n";
    }

    std::cout << std::flush;
}