#include "entity.h"
#include "raylib.h"

void Player::move() {
    if (IsKeyDown(KEY_RIGHT)) {
        body_.x_ += speed_;
    } 
    if (IsKeyDown(KEY_LEFT)) {
        body_.x_ -= speed_;
    } 
    if (IsKeyDown(KEY_DOWN)) {
        body_.y_ += speed_;
    } 
    if (IsKeyDown(KEY_UP)) {
        body_.y_ -= speed_;
    }
}

void Entity::draw() const {
    DrawRectangle(body_.x_, body_.y_, body_.w_, body_.h_, BLUE);
}

void Box::pushed(const Body& body) {
    if (body.x_ + body.w_ > body_.x_ && body.x_ < body_.x_ + body_.w_ &&
        body.y_ + body.h_ > body_.y_ && body.y_ < body_.y_ + body_.h_) {
        
        body_.x_ += body.x_ + body.w_ - body_.x_;
    }
}