#pragma once
#include "entity.h"
#include <vector>

class Game {
public:
    const Player& getPlayer() const { return player_; }
    Player& getPlayer() { return player_; }
    const std::vector<Box>& getBoxes() const { return boxs_; }
    std::vector<Box>& getBoxes() { return boxs_; }
    bool isRunning() const { return running; }
    void drawBoxes() const ;
    void pushBoxes(const std::vector<Body>& body) ;
    std::vector<Body> getBodies() const ;
private:
    Player player_;
    std::vector<Box> boxs_;
    bool running = true;
};