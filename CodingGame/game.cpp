#include "game.h"
#include "raylib.h"

void Game::drawBoxes() const {
    for (const auto& box : boxs_) {
        box.draw();
    }
}

void Game::pushBoxes(const std::vector<Body>& bodies) {
    for (auto& box : boxs_) {
        for (const auto& body : bodies) {
            box.pushed(body);
        }
    }
}

std::vector<Body> Game::getBodies() const {
    std::vector<Body> bodies;
    bodies.push_back(player_.getBody());
    for (const auto& box : boxs_) {
        bodies.push_back(box.getBody());
    }
    return bodies;
}