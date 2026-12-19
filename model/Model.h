#ifndef OOP_MODEL_H
#define OOP_MODEL_H

#include <vector>
#include <memory>
#include "Tile.h"
#include "Lemming.h"
#include "Trigger.h"
#include "../levels/Level.h"

class Model {
public:
    Model(int w, int h);

    const Tile& tileAt(int x, int y) const;
    void setTile(int x, int y, std::unique_ptr<Tile> tile);

    int W() const { return w; }
    int H() const { return h; }


    void addLemming(Lemming&& l) { lemmings.push_back(std::move(l)); }
    void update();

    const Lemming& getLemming(size_t index) const { return lemmings.at(index); }
    size_t lemmingCount() const { return lemmings.size(); }

    const std::vector<Lemming>& getLemmings() const { return lemmings; }
    Trigger* triggerAt(int x, int y);
    const Trigger* triggerAt(int x, int y) const;
    void placeTrigger(int x, int y, TriggerType type);

    void setRequiredToSave(int count) { requiredToSave = count; }
    void loadLevel(const Level& level);
    int getSavedCount() const { return savedCount; }
    int getRequiredToSave() const { return requiredToSave; }
    bool isGameWon() const { return gameWon; }
    bool isGameLost() const { return gameLost; }
    bool isGameOver() const { return gameWon || gameLost; }

    int getSpawnDelay() const { return spawnDelay; }
    int getTotalLemmings() const { return totalLemmings; }
    int getSpawnX() const { return spawnX; }
    int getSpawnY() const { return spawnY; }

private:
    int w, h;
    int spawnDelay = 4;
    int totalLemmings = 5;
    int spawnX = 0;
    int spawnY = 0;
    int savedCount = 0;
    int requiredToSave = 0;
    bool gameWon = false;
    bool gameLost = false;
    std::vector<std::unique_ptr<Tile>> grid;
    std::vector<Lemming> lemmings;
    std::vector<std::unique_ptr<Trigger>> triggers;
};


#endif //OOP_MODEL_H
