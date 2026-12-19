#include "Model.h"
#include "Walker.h"
#include "Tile.h"
#include <iostream>

Model::Model(int w, int h) : w(w), h(h) {
    grid.reserve(w*h);
    triggers.resize(w * h);
    for (int i = 0; i < w * h; ++i) {
        grid.push_back(std::make_unique<Air>());
    }
}

const Tile& Model::tileAt(int x, int y) const {
    if (x < 0 || x >= w || y < 0 || y >= h) {
        static Air air;
        return air;
    }
    return *grid[y * w + x];
}

void Model::setTile(int x, int y, std::unique_ptr<Tile> tile) {
    if (x >= 0 && x < w && y >= 0 && y < h) {
        grid[y * w + x] = std::move(tile);
    }
}

void Model::update() {
    for (auto &lemming: lemmings) {
        if (!lemming.alive) continue;

        if (lemming.x < 0) lemming.x = 0;
        if (lemming.x >= w) lemming.x = w - 1;
        if (lemming.y < 0) lemming.y = 0;
        if (lemming.y >= h) lemming.y = h - 1;

        Trigger *trig = triggerAt(lemming.x, lemming.y);
        if (trig) {
            trig->apply(lemming, *this);
            if (!trig->isReusable()) {
                triggers[lemming.y * w + lemming.x] = nullptr;
            }
        }

        if (lemming.role) {
            lemming.role->update(lemming, *this);
        }

        if (lemming.alive && lemming.role->survivesFall()) {
            const Tile &below = tileAt(lemming.x, lemming.y + 1);
            if (below.isSolid()) {
                lemming.role = std::make_unique<Walker>();
            }
        }

        const Tile &currentTile = tileAt(lemming.x, lemming.y);
        if (currentTile.isExit()) {
            lemming.alive = false;
            savedCount++;

            if (savedCount >= requiredToSave) {
                gameWon = true;
                return;
            }
        }

        if (!gameWon && !gameLost) {
            bool allProcessed = true;
            for (const auto &l: lemmings) {
                if (l.alive) {
                    allProcessed = false;
                    break;
                }
            }
            if (allProcessed) {
                gameLost = true;
            }
        }
    }
}

void Model::placeTrigger(int x, int y, TriggerType type) {
    if (x < 0 || x >= w || y < 0 || y >= h) return;
    if (tileAt(x,y).isSolid()) return;
    int idx = y * w + x;
    if (triggers[idx]) {
        TriggerType existingType = triggers[idx]->getType();
        if (existingType == type) {
            return;
        }
    }
    for (const auto& l : lemmings) {
        if (l.alive && l.x == x && l.y == y) {
            return; //на клетке лемминг->не ставим
        }
    }
    if (type == TriggerType::Climber) {
        if (x == 0 || x == w - 1) {
            return;
        }
        const Tile& below = tileAt(x, y + 1);
        if (!below.isSolid()) return;

        const Tile& left = tileAt(x - 1, y);
        const Tile& right = tileAt(x + 1, y);

        if (!left.isSolid() && !right.isSolid()) {
            return;
        }
    }

    switch (type) {
        case TriggerType::Umbrella:
            triggers[idx] = std::make_unique<UmbrellaTrigger>();
            break;
        case TriggerType::Shovel:
            triggers[idx] = std::make_unique<ShovelTrigger>();
            break;
        case TriggerType::Climber:
            triggers[idx] = std::make_unique<ClimberTrigger>();
            break;
        default:
            break;
    }
}

Trigger* Model::triggerAt(int x, int y) {
    if (x < 0 || x >= w || y < 0 || y >= h) return nullptr;
    return triggers[y * w + x].get();
}

const Trigger* Model::triggerAt(int x, int y) const {
    if (x < 0 || x >= w || y < 0 || y >= h) return nullptr;
    return triggers[y * w + x].get();
}

void Model::loadLevel(const Level& level) {
    std::cerr << "[DEBUG] Level loaded: width=" << level.width
              << ", height=" << level.height
              << ", map rows=" << level.map.size() << "\n";

    lemmings.clear();
    triggers.clear();
    grid.clear();
    savedCount = 0;
    gameWon = false;
    gameLost = false;

    w = level.width;
    h = level.height;
    requiredToSave = level.requiredToSave;

    spawnDelay = level.spawnDelay;
    totalLemmings = level.totalLemmings;
    spawnX = level.spawnX;
    spawnY = level.spawnY;

    grid.resize(w * h);
    triggers.resize(w * h);
    for (int i = 0; i < w * h; ++i) {
        grid[i] = std::make_unique<Air>();
    }

    for (int y = 0; y < h && y < static_cast<int>(level.map.size()); ++y) {
        const std::string& row = level.map[y];
        for (int x = 0; x < w && x < static_cast<int>(row.size()); ++x) {
            char c = row[x];
            switch (c) {
                case '#':
                    setTile(x, y, std::make_unique<Dirt>());
                    break;
                case '=':
                    setTile(x, y, std::make_unique<Steel>());
                    break;
                case '0':
                    setTile(x, y, std::make_unique<Exit>());
                    break;
                default:
                    setTile(x, y, std::make_unique<Air>());
                    break;
            }
        }
    }
}