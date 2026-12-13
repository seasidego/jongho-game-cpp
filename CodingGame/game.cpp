#include "game.h"
#include "raylib.h"

void Game::addBox(const Box& box) {
    boxs_.push_back(box);
}

void Game::drawBoxes() const {
    for (const auto& box : boxs_) {
        box.draw();
    }
}

void Game::pushBoxes(const std::vector<const Body*>& bodies) {
    for (auto& box : boxs_) {
        for (const auto body : bodies) {
            if (body == nullptr) {
                continue;
            }
            if (box.getBody().id_ == body->id_) {
                continue;
            }
            box.pushed(*body);
        }
    }
}

std::vector<const Body*> Game::getBodies() const {
    std::vector<const Body*> bodies;
    bodies.push_back(&player_.getBody());
    for (const auto& box : boxs_) {
        bodies.push_back(&box.getBody());
    }
    return bodies;
}