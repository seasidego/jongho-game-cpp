#include "entity.h"
#include "raylib.h"

void Player::move() {
    if (IsKeyPressed(KEY_RIGHT)) {
        body_.x_ += speed_;
    } 
    if (IsKeyPressed(KEY_LEFT)) {
        body_.x_ -= speed_;
    } 
    if (IsKeyPressed(KEY_DOWN)) {
        body_.y_ += speed_;
    } 
    if (IsKeyPressed(KEY_UP)) {
        body_.y_ -= speed_;
    }
}

void Entity::draw() const {
    DrawRectangle(body_.x_, body_.y_, body_.w_, body_.h_, BLUE);
}

void Box::pushed(const Body& other) {
    if (other.x_ + other.w_ > body_.x_ && other.x_ < body_.x_ + body_.w_ &&
        other.y_ + other.h_ > body_.y_ && other.y_ < body_.y_ + body_.h_) {
        if (IsKeyPressed(KEY_RIGHT)) {
            body_.x_ += other.w_;
        }
        if (IsKeyPressed(KEY_LEFT)) {
            body_.x_ -= other.w_;
        }
        if (IsKeyPressed(KEY_DOWN)) {
            body_.y_ += other.h_;
        }
        if (IsKeyPressed(KEY_UP)) {
            body_.y_ -= other.h_;
        }
    }
}