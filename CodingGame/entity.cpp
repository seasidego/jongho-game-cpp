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
            // 상자가 null이 아니고, 플레이어가 아니고, 움직였을떄 겹치는 경우 {
            if (other->bodyType_ == BodyType::CanGoThrough) {
                continue;
            }
            if (other != nullptr && other != &body_ && overlapsAfterMove(body_, dx, dy, *other)) {
                if (other->bodyType_ != BodyType::CanBePushed) {
                    return false;
                }
                chain.push_back(other);
            }
        }

        return true;
    };

    if (IsKeyPressed(KEY_RIGHT) && tryMove(speed_, 0)) {
        lastPushed_ = 1;
        body_.x_ += speed_;
    }
    if (IsKeyPressed(KEY_LEFT) && tryMove(-speed_, 0)) {
        lastPushed_ = 2;
        body_.x_ -= speed_;
    }
    if (IsKeyPressed(KEY_DOWN) && tryMove(0, speed_)) {
        lastPushed_ = 3;
        body_.y_ += speed_;
    }
    if (IsKeyPressed(KEY_UP) && tryMove(0, -speed_)) {
        lastPushed_ = 4;
        body_.y_ -= speed_;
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