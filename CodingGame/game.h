#pragma once
#include "entity.h"

class Game {
public:
    const Player& getPlayer() const { return player_; }
    Player& getPlayer() { return player_; }
    const Box& getBox() const { return box_; }
    Box& getBox() { return box_; }
    bool isRunning() const { return running; }
private:
    Player player_;
    Box box_;
    bool running = true;
};
