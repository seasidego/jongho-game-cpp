#include "game.h"
#include "raylib.h"
#include <algorithm>
#include <iostream>

void Game::addBox(const Box& box) {
    boxs_.push_back(box);
}

void Game::drawBoxes() const {
    for (const auto& box : boxs_) {
        box.draw();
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
    for (const Body* body : bodies) {
        if (body == nullptr) {
            continue;
        }
        DrawText(
            TextFormat("ID: %d, Distance: %.2f", body->id_, body->distanceToPlayer_),
            10,
            10 + 20 * row++,
            20,
            body->color_);
    }

    return bodies;
}