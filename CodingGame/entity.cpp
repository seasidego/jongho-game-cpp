#include "entity.h"
#include "raylib.h"
#include <iostream>

void Player::move() {
    if (IsKeyPressed(KEY_RIGHT)) {
        body_.x_ += speed_;
        lastPushed_ = 1;
    } 
    if (IsKeyPressed(KEY_LEFT)) {
        body_.x_ -= speed_;
        lastPushed_ = 2;
    } 
    if (IsKeyPressed(KEY_DOWN)) {
        body_.y_ += speed_;
        lastPushed_ = 3;
    } 
    if (IsKeyPressed(KEY_UP)) {
        body_.y_ -= speed_;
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