#include "entity.h"
#include "raylib.h"
#include <algorithm>
#include <iostream>

void Player::move(const std::vector<Body*>& bodies) {
    // Check collisions at a proposed position without changing the body.
    const auto overlapsAfterMove = [](const Body& moving, float dx, float dy, const Body& other) {
        return moving.x_ + dx < other.x_ + other.w_ &&
               moving.x_ + dx + moving.w_ > other.x_ &&
               moving.y_ + dy < other.y_ + other.h_ &&
               moving.y_ + dy + moving.h_ > other.y_;
    };
    // Keep the entire body inside the window after moving.
    const auto isWithinScreen = [](const Body& body, float dx, float dy) {
        //get screen width and height from raylib
        return body.x_ + dx >= 0 && body.y_ + dy >= 0 &&
               body.x_ + dx + body.w_ <= GetScreenWidth() &&
               body.y_ + dy + body.h_ <= GetScreenHeight();
    };
    const auto tryMove = [&](float dx, float dy) {
        if (!isWithinScreen(body_, dx, dy)) {
            return false;
        }

        // Find every body that must move, including any bodies blocking that chain.
        std::vector<Body*> chain;
        for (Body* other : bodies) {
            if (other != nullptr && other != &body_ &&
                overlapsAfterMove(body_, dx, dy, *other)) {
                if (!other->canBePushed_) {
                    return false;
                }
                chain.push_back(other);
            }
        }

        for (std::size_t i = 0; i < chain.size(); ++i) {
            Body* moving = chain[i];
            if (!isWithinScreen(*moving, dx, dy)) {
                return false;
            }

            for (Body* other : bodies) {
                if (other == nullptr || other == &body_ || other == moving ||
                    std::find(chain.begin(), chain.end(), other) != chain.end()) {
                    continue;
                }
                if (overlapsAfterMove(*moving, dx, dy, *other)) {
                    if (!other->canBePushed_) {
                        return false;
                    }
                    chain.push_back(other);
                }
            }
        }

        // Apply the move only after the whole chain has been checked.
        for (Body* pushed : chain) {
            pushed->x_ += dx;
            pushed->y_ += dy;
        }
        body_.x_ += dx;
        body_.y_ += dy;
        return true;
    };

    if (IsKeyPressed(KEY_RIGHT) && tryMove(speed_, 0)) {
        lastPushed_ = 1;
    }
    if (IsKeyPressed(KEY_LEFT) && tryMove(-speed_, 0)) {
        lastPushed_ = 2;
    }
    if (IsKeyPressed(KEY_DOWN) && tryMove(0, speed_)) {
        lastPushed_ = 3;
    }
    if (IsKeyPressed(KEY_UP) && tryMove(0, -speed_)) {
        lastPushed_ = 4;
    }
}

void Entity::draw() const {
    DrawRectangle(body_.x_, body_.y_, body_.w_, body_.h_, body_.color_);
}

bool Body::pushed(const Body& other, int lastPushed) {
    if (other.x_ + other.w_ > x_ && other.x_ < x_ + w_ &&
        other.y_ + other.h_ > y_ && other.y_ < y_ + h_) {
        std::cout << "Pushed: " << id_ << " by " << other.id_ << std::endl;
        if (lastPushed == 1) {
            x_ += other.w_;
        }
        if (lastPushed == 2) {
            x_ -= other.w_;
        }
        if (lastPushed == 3) {
            y_ += other.h_;
        }
        if (lastPushed == 4) {
            y_ -= other.h_;
        }
        return true;
        // if (IsKeyPressed(KEY_RIGHT)) {
        //     x_ += other.w_;
        // }
        // if (IsKeyPressed(KEY_LEFT)) {
        //     x_ -= other.w_;
        // }
        // if (IsKeyPressed(KEY_DOWN)) {
        //     y_ += other.h_;
        // }
        // if (IsKeyPressed(KEY_UP)) {
        //     y_ -= other.h_;
        // }
    }
    return false;
}