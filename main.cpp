#include <iostream>
#include <thread>
#include <chrono>
#include "model/Model.h"
#include "model/Lemming.h"
#include "controller/Controller.h"
#include "view/View.h"
#include "levels/Level.h"
#include "levels/LevelLoader.h"

int main() {
    std::cout << "=== GAME START ===" << std::endl;
    std::cout << "\x1b[2J\x1b[?25l";

    Model model(15, 8);
    View view;
    Controller controller(0, 0);

    const std::vector<std::string> levelFiles = {
            "levels/level1.txt",
            "levels/level2.txt",
            "levels/level3.txt"
    };
    int currentLevel = 0;

    auto loadCurrentLevel = [&]() {
        try {
            Level level = LevelLoader::load(levelFiles[currentLevel]);
            model.loadLevel(level);
            controller.resetNextLevelRequest();
            std::cout << "\x1b[2J\x1b[H";
            std::cout << "Level " << (currentLevel + 1) << " loaded.\n";
        } catch (const std::exception& e) {
            std::cout << "\x1b[2J\x1b[H";
            std::cout << "ERROR: " << e.what() << "\n";
            std::cout << "Press Q to exit.\n";
        }
    };
    loadCurrentLevel();

    auto lastUpdate = std::chrono::steady_clock::now();
    const auto updateInterval = std::chrono::milliseconds(200);
    int spawnTimer = 0;
    int lemmingsSpawned = 0;

    while (controller.isRunning()) {
        controller.handleInput(model);

        if (controller.isNextLevelRequested()) {
            currentLevel = (currentLevel + 1) % levelFiles.size();
            loadCurrentLevel();
            spawnTimer = 0;
            lemmingsSpawned = 0;
            lastUpdate = std::chrono::steady_clock::now();
            continue;
        }

        //уровень пройден или проигран ждём N или Q
        if (model.isGameOver()) {
            view.draw(model, controller.getCursorX(), controller.getCursorY(), controller.getSelectedTrigger(), currentLevel + 1);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }

        //cпавн
        if (spawnTimer >= model.getSpawnDelay() && lemmingsSpawned < model.getTotalLemmings()) {
            model.addLemming(Lemming(model.getSpawnX(), model.getSpawnY(), 1));
            spawnTimer = 0;
            lemmingsSpawned++;
        } else {
            spawnTimer++;
        }

        auto now = std::chrono::steady_clock::now();
        if (now - lastUpdate >= updateInterval) {
            model.update();
            lastUpdate = now;
        }

        view.draw(model, controller.getCursorX(), controller.getCursorY(), controller.getSelectedTrigger(), currentLevel + 1);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    std::cout << "\x1b[?25h";
    std::cerr << "\n*** GAME EXITED ***\n";
    return 0;
}