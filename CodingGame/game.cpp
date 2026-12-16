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

void Game::drawTexts() const {
    for (const auto& box : boxs_) {
        box.drawText();
    }
    for (const auto& key : keys_) {
        key.drawText();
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
        if (box.checkEvent(getBoxies()) == EventType::NEQFive) {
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

void Game::deletePrinted() {
    std::vector<int> willBeDeleted = {};
    std::erase_if(boxs_, [](const Box& box) {
        return box.getBoxType() == BoxType::Printed;
    });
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
        std::cout << "open the door" << std::endl;
    }
}