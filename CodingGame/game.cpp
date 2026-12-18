#include "game.h"
#include "entity.h"
#include "raylib.h"
#include <algorithm>
#include <iostream>
#include <string>

void Game::addBox(const Box& box) {
    boxs_.push_back(box);
}

void Game::addKey(const Box& key) {
    keys_.push_back(key);
}

void Game::addDoor(const Box& door) {
    doors_.push_back(door);
}

void Game::addUI(const Box& ui) {
    UIs_.push_back(ui);
}

void Game::drawBoxes() const {
    for (const auto& box : boxs_) {
        box.draw();
    }
}

void Game::drawKeys() const {
    for (const auto& key : keys_) {
        key.draw();
    }
}

void Game::drawDoors() const {
    for (const auto& door : doors_) {
        door.draw();
    }
}

void Game::drawUIs() const {
    for (const auto& ui : UIs_) {
        ui.draw();
    }
}

void Game::drawTexts() const {
    for (const auto& box : boxs_) {
        box.drawText();
    }
    for (const auto& key : keys_) {
        key.drawText();
    }
    for (const auto& door : doors_) {
        door.drawText();
    }
    for (const auto& ui : UIs_) {
        ui.drawText();
    }
}

void Game::pushBoxes() {
    std::vector<Body*> bodies = getBodiesCanBePushed();
    // std::cout << "____________________________" << std::endl;
    for (Body* box : bodies) {
        for (const Body* body : bodies) {
            if (body == nullptr) {
                continue;
            }
            // because player is the first element that added to the vector
            if (box->id_ == 0) {
                continue;
            }
            if (box->id_ == body->id_) {
                continue;
            }
            if (box->pushed(*body, player_.lastPushed_)) {
                break;
            }
        }
    }
}

const std::vector<Body*> Game::getBodies() {
    std::vector<Body*> bodies;
    Body& playerBody = player_.getBody();

    for (auto& box : boxs_) {
        Body& boxBody = box.getBody();
        boxBody.calculateDistanceToPlayer(playerBody);
        bodies.push_back(&boxBody);
    }
    playerBody.calculateDistanceToPlayer(playerBody);
    bodies.push_back(&playerBody);

    std::sort(bodies.begin(), bodies.end(), [](const Body* lhs, const Body* rhs) {
        return *lhs < *rhs;
    });
    
    // int row = 0;
    // for (const Body* body : bodies) {
    //     if (body == nullptr) {
    //         continue;
    //     }
    //     DrawText(
    //         TextFormat("ID: %d, Distance: %.2f", body->id_, body->distanceToPlayer_),
    //         10,
    //         10 + 20 * row++,
    //         20,
    //         body->color_);
    // }

    return bodies;
}

std::vector<Body*> Game::getBodiesCanBePushed() {
    std::vector<Body*> bodies;
    Body& playerBody = player_.getBody();

    for (auto& box : boxs_) {
        Body& boxBody = box.getBody();
        if (boxBody.bodyType_ != BodyType::CanBePushed) {
            continue;
        }
        boxBody.calculateDistanceToPlayer(playerBody);
        bodies.push_back(&boxBody);
    }
    playerBody.calculateDistanceToPlayer(playerBody);
    bodies.push_back(&playerBody);

    std::sort(bodies.begin(), bodies.end(), [](const Body* lhs, const Body* rhs) {
        return *lhs < *rhs;
    });
    
    int row = 0;
    // for (const Body* body : bodies) {
    //     if (body == nullptr) {
    //         continue;
    //     }
    //     DrawText(
    //         TextFormat("ID: %d, Distance: %.2f", body->id_, body->distanceToPlayer_),
    //         10,
    //         10 + 20 * row++,
    //         20,
    //         body->color_);
    // }

    return bodies;
}

const std::vector<Box*> Game::getBoxies() {
    std::vector<Box*> boxies;
    for (auto& box : boxs_) {
        boxies.push_back(&box);
    }
    return boxies;
}

void Game::checkEvents() {
    for (auto& box : boxs_) {
        if (box.checkEvent(getBoxies()) == EventType::NEQFive || box.checkEvent(getBoxies()) == EventType::LoopFiveTime) {
            if (valueBeforeChange_ != 5) {
                value_ = 5;
                deletePrinted();
            }
        }
        else if (box.checkEvent(getBoxies()) == EventType::NIsNotFive) {
            if (valueBeforeChange_ != 0) {
                value_ = 0;
                deletePrinted();
                valueBeforeChange_ = 0;
            }
        }
    }
}

void Game::changeValueDisplay() {
    for (auto& box : boxs_) {
        if (box.getBoxType() == BoxType::DisplayValue) {
            box.getBody().changeText(std::to_string(value_));
        }
    }
}

void Game::stageEffects() {
    if (stage_ == 1) {
        if (value_ == 5 && valueBeforeChange_ != 5) {
            for (auto& box : boxs_) {
                if (box.getBoxType() == BoxType::Printer) {
                    auto body = box.getBody();
                    addBox(Box(body.x_ + 50, body.y_, 50, 50, GRAY, BodyType::CanBePushed, "N", 30, BLACK, BoxType::Printed));
                    valueBeforeChange_ = 5;
                }
            }
        }
    }
    else {
        if (value_ == 5 && valueBeforeChange_ != 5) {
            for (auto& box : boxs_) {
                if (box.getBoxType() == BoxType::Printer) {
                    auto body = box.getBody();
                    addBox(Box(body.x_ + 50, body.y_, 50, 50, GRAY, BodyType::CanBePushed, "N", 30, BLACK, BoxType::Printed));
                }
            }
            valueBeforeChange_ = 5;
        }
    }
    
}

void Game::deletePrinted() {
    std::vector<int> willBeDeleted = {};
    std::erase_if(boxs_, [](const Box& box) {
        return box.getBoxType() == BoxType::Printed;
    });
}

void Game::deleteAll() {
    boxs_.clear();
    keys_.clear();
    doors_.clear();
}

bool Game::isKeyActive() {
    int active = 0;
    for (const auto& key : keys_) {
        for (const auto& box : boxs_) {
            if (isOverlap(key.getBody(), 0, 0, box.getBody())) {
                active += 1;
                break;
            }
        }
    }
    if (keyActive_ == active) {
        return true;
    }
    return false;
}

void Game::openTheDoor() {
    if (isKeyActive()) {
        for (auto& door : doors_) {
            door.getBody().color_ = YELLOW;
            if (isOverlap(door.getBody(), 0, 0, player_.getBody())) {
                if (stage_ == 2) {
                    deleteAll();
                    addUI(Box(0, 0, 1200, 600, BLACK, BodyType::CannotBePushed, "Clear!", 30, WHITE, BoxType::UI));
                    return;
                }
                stage_ = 2;
                isStageChanged_ = false;
                std::cout << stage_ << std::endl;
            }
        }
    } else {
        for (auto& door : doors_) {
            door.getBody().color_ = BLACK;
        }
    }
}

void Game::changeStage() {
    if (isStageChanged_ == false) {
        if (stage_ == 1) {
            player_.getBody().x_ = 0;
            player_.getBody().y_ = 100;
            addBox(Box(0, 0, 50, 50, BLACK, BodyType::CannotBePushed, "n", 30, WHITE));
            addBox(Box(50, 0, 50, 50, BLACK, BodyType::CannotBePushed, "=", 30, WHITE));
            addBox(Box(100, 0, 50, 50, BLACK, BodyType::CannotBePushed, "0", 30, WHITE, BoxType::DisplayValue));
            addBox(Box(150, 0, 400, 50, BLACK, BodyType::CannotBePushed, " ", 30, WHITE));

            addBox(Box(0, 50, 50, 50, GRAY, BodyType::CannotBePushed, "if", 30, BLACK));
            addBox(Box(50, 50, 50, 50, GRAY, BodyType::CannotBePushed, "n", 30, BLACK));
            addBox(Box(100, 50, 50, 50, GRAY, BodyType::CannotBePushed, "==", 30, BLACK));
            addBox(Box(150, 50, 50, 50, GRAY, BodyType::CannotBePushed, "5", 30, BLACK));
            addBox(Box(200, 50, 50, 50, GRAY, BodyType::CannotBePushed, ":", 30, BLACK));
            addBox(Box(250, 50, 50, 50, GRAY, BodyType::CannotBePushed, "print", 20, BLACK));
            addBox(Box(300, 50, 50, 50, GRAY, BodyType::CannotBePushed, "n", 30, BLACK));

            addBox(Box(300, 300, 50, 50, GRAY, BodyType::CanBePushed, "n", 30, BLACK, BoxType::Value));
            addBox(Box(200, 200, 50, 50, GRAY, BodyType::CanBePushed, "=", 30, BLACK, BoxType::Assignment));
            addBox(Box(400, 350, 50, 50, GRAY, BodyType::CanBePushed, "5", 30, BLACK, BoxType::Number));

            addBox(Box(1000, 300, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));

            addKey(Box(800, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));
            addDoor(Box(1100, 500, 50, 50, BLACK, BodyType::CanGoThrough, "D", 30, WHITE, BoxType::Door));

            for (int i = 0; i < 11; ++i) {
                addBox(Box(500, 50 * i, 50, 50, BLACK, BodyType::CannotBePushed, "", 20, BLACK));
            }
            isStageChanged_ = true;
            keyActive_ = 1;
        }
        else {
            player_.getBody().x_ = 0;
            player_.getBody().y_ = 100;
            deleteAll();
            addBox(Box(0, 0, 50, 50, BLACK, BodyType::CannotBePushed, "n", 30, WHITE));
            addBox(Box(50, 0, 50, 50, BLACK, BodyType::CannotBePushed, "=", 30, WHITE));
            addBox(Box(100, 0, 50, 50, BLACK, BodyType::CannotBePushed, "0", 30, WHITE, BoxType::DisplayValue));
            addBox(Box(150, 0, 400, 50, BLACK, BodyType::CannotBePushed, " ", 30, WHITE));

            addBox(Box(0, 50, 50, 50, GRAY, BodyType::CannotBePushed, "if", 30, BLACK));
            addBox(Box(50, 50, 50, 50, GRAY, BodyType::CannotBePushed, "n", 30, BLACK));
            addBox(Box(100, 50, 50, 50, GRAY, BodyType::CannotBePushed, "==", 30, BLACK));
            addBox(Box(150, 50, 50, 50, GRAY, BodyType::CannotBePushed, "1~5", 30, BLACK));
            addBox(Box(200, 50, 50, 50, GRAY, BodyType::CannotBePushed, ":", 30, BLACK));
            addBox(Box(250, 50, 50, 50, GRAY, BodyType::CannotBePushed, "print", 20, BLACK));
            addBox(Box(300, 50, 50, 50, GRAY, BodyType::CannotBePushed, "n", 30, BLACK));

            addBox(Box(200, 500, 50, 50, GRAY, BodyType::CanBePushed, "n", 30, BLACK, BoxType::Value));
            addBox(Box(300, 250, 50, 50, GRAY, BodyType::CanBePushed, "+=", 30, BLACK, BoxType::Plus));
            addBox(Box(200, 250, 50, 50, GRAY, BodyType::CanBePushed, "1", 30, BLACK, BoxType::Number));
            addBox(Box(100, 100, 50, 50, GRAY, BodyType::CanBePushed, "for", 25, BLACK, BoxType::For));
            addBox(Box(250, 150, 50, 50, GRAY, BodyType::CanBePushed, "i", 30, BLACK, BoxType::i));
            addBox(Box(300, 300, 50, 50, GRAY, BodyType::CanBePushed, "in", 30, BLACK, BoxType::In));
            addBox(Box(350, 450, 50, 50, GRAY, BodyType::CanBePushed, "range", 17, BLACK, BoxType::Range));
            addBox(Box(300, 400, 50, 50, GRAY, BodyType::CanBePushed, "(5)", 20, BLACK, BoxType::Five));

            addBox(Box(1000, 200, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));
            addBox(Box(950, 350, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));
            addBox(Box(900, 200, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));
            addBox(Box(1000, 450, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));
            addBox(Box(800, 250, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));

            addKey(Box(800, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));
            addKey(Box(850, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));
            addKey(Box(900, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));
            addKey(Box(750, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));
            addKey(Box(700, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));

            addDoor(Box(1100, 500, 50, 50, BLACK, BodyType::CanGoThrough, "D", 30, WHITE, BoxType::Door));

            for (int i = 0; i < 11; ++i) {
                addBox(Box(500, 50 * i, 50, 50, BLACK, BodyType::CannotBePushed, "", 20, BLACK));
            }
            isStageChanged_ = true;
            keyActive_ = 5;
        }
    }
}

