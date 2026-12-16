#pragma once
#include "entity.h"
#include <vector>
#include <string>

class Game {
public:
    const Player& getPlayer() const { return player_; }
    Player& getPlayer() { return player_; }
    const std::vector<Box>& getBoxes() const { return boxs_; }
    std::vector<Box>& getBoxes() { return boxs_; }
    bool isRunning() const { return running; }
    void drawBoxes() const ;
    void drawTexts() const ;
    void checkEvents();
    void pushBoxes() ;
    const std::vector<Body*> getBodies();
    const std::vector<Box*> getBoxies();
    std::vector<Body*> getBodiesCanBePushed() ;
    void addBox(const Box& box) ;
    void addKey(const Box& box) ;
    void changeValueDisplay();
    void stageEffects();
    void deletePrinted();
    bool isKeyActive();
    void openTheDoor();
    void drawKeys() const;

    int screenWidth_ = 1200;
    int screenHeight_ = 600;
    int value_ = 0;
private:
    Player player_{BLUE};
    std::vector<Box> boxs_;
    std::vector<Box> keys_;
    bool running = true;
    int valueBeforeChange_ = 0;
    int keyActive_ = 1;
};