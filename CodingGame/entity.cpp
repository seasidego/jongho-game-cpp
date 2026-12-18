#include "entity.h"
#include "raylib.h"
#include <algorithm>
#include <iostream>

bool isOverlap(const Body& body, float dx, float dy, const Body& other) {
    return body.x_ + dx < other.x_ + other.w_ &&
    body.x_ + dx + body.w_ > other.x_ &&
    body.y_ + dy < other.y_ + other.h_ &&
    body.y_ + dy + body.h_ > other.y_;
}

void Player::move(const std::vector<Body*>& bodies) {
    // Check collisions at a proposed position without changing the body.

    // Keep the entire body inside the window after moving.
    const auto isWithinScreen = [](const Body& body, float dx, float dy) {
        //get screen width and height from raylib
        return body.x_ + dx >= 0 && body.y_ + dy >= 0 &&
               body.x_ + dx + body.w_ <= GetScreenWidth() &&
               body.y_ + dy + body.h_ <= GetScreenHeight();
    };

    const auto tryMove = [&](float dx, float dy) {
        bool foundNext = true;
        // Find every body that must move, including any bodies blocking that chain.
        std::vector<Body*> chain;
        chain.push_back(&getBody());
        // for (Body* other : bodies) {
        //     if (other != nullptr) {
        //         return false;
        //     }
        //     // 상자가 null이 아니고, 플레이어가 아니고, 움직였을떄 겹치는 경우 {
        //     if (other->bodyType_ == BodyType::CanGoThrough) {
        //         continue;
        //     }
        //     if (other != &body_ && overlapsAfterMove(body_, dx, dy, *other)) {
        //         if (other->bodyType_ != BodyType::CanBePushed) {
        //             return false;
        //         }
        //         chain.push_back(other);
        //     }
        // }

        while (foundNext && !chain.empty()) {
            foundNext = false;
            Body* currentLast = chain.back();
            for (Body* other : bodies) {
                if (other == nullptr) { 
                    return false;
                }
                // 상자가 null이 아니고, 플레이어가 아니고, 움직였을떄 겹치는 경우 {
                if (other->bodyType_ == BodyType::CanGoThrough) {
                    continue;
                }
                if (other != currentLast) {
                    if (isOverlap(*currentLast, dx, dy, *other)) {
                        if (other->bodyType_ == BodyType::CannotBePushed) {
                            return false;
                        }
                        chain.push_back(other);
                        foundNext = true;
                    }
                } 
            }
        }
   
        auto lastBody = chain.back();
        if (!isWithinScreen(*lastBody, dx, dy)) {
            return false;
        }
        for (Body* other : bodies) {
            if (isOverlap(*lastBody, dx, dy, *other) && other->bodyType_ == BodyType::CannotBePushed) {
                return false;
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

void Entity::drawText() const {
    if (!body_.text_.empty()) {
        int textWidth = MeasureText(body_.text_.c_str(), body_.fontSize_);
        
        // 사각형의 가로/세로 중앙 좌표 계산 (멤버 변수명 w_, h_ 기준)
        int textX = body_.x_ + (body_.w_ - textWidth) / 2;
        int textY = body_.y_ + (body_.h_ - body_.fontSize_) / 2;

        DrawText(body_.text_.c_str(), textX, textY, body_.fontSize_, body_.textColor_);
    }
}

bool Body::pushed(const Body& other, int lastPushed) {
    if (other.x_ + other.w_ > x_ && other.x_ < x_ + w_ &&
        other.y_ + other.h_ > y_ && other.y_ < y_ + h_) {
        // std::cout << "Pushed: " << id_ << " by " << other.id_ << std::endl;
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

EventType Box::checkEvent(const std::vector<Box*>& boxies) const {
    const auto overlapsAfterMove = [this](float dx, float dy, const Body& other) {
        return body_.x_ + dx < other.x_ + other.w_ &&
               body_.x_ + dx + body_.w_ > other.x_ &&
               body_.y_ + dy < other.y_ + other.h_ &&
               body_.y_ + dy + body_.h_ > other.y_;
    };
    
    if (boxType_ != BoxType::Assignment && boxType_ != BoxType::For) {
        return EventType::None;
    }

    int complitionMax = 0;
    int complitionValue = 0;
    EventType event = EventType::None;
    
    switch (boxType_) {
        case BoxType::Assignment:
            complitionMax = 2;
            event = EventType::NEQFive;
            break;
        case BoxType::For :
            complitionMax = 7;
            event = EventType::LoopFiveTime;
            break;
    }

    for (const auto& box : boxies) {
        if (overlapsAfterMove(50, 0, box->getBody()) ) {
            if (box->boxType_ == BoxType::Number) {
                if (boxType_ == BoxType::Assignment) {
                    complitionValue++;            
                }
            }
            if (box->boxType_ == BoxType::i) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;   
                }
            } 
        }
        if (overlapsAfterMove(100, 0, box->getBody()) ) {
            if (box->boxType_ == BoxType::In) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;            
                }
            } 
        }
        if (overlapsAfterMove(150, 0, box->getBody()) ) {
            if (box->boxType_ == BoxType::Range) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;            
                }
            } 
        }
         if (overlapsAfterMove(200, 0, box->getBody()) ) {
            if (box->boxType_ == BoxType::Five) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;            
                }
            } 
        }
        if (overlapsAfterMove(50, 50, box->getBody()) ) {
            if (box->boxType_ == BoxType::Value) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;            
                }
            } 
        }
        if (overlapsAfterMove(100, 50, box->getBody()) ) {
            if (box->boxType_ == BoxType::Plus) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;
                }
            } 
        }
        if (overlapsAfterMove(150, 50, box->getBody()) ) {
            if (box->boxType_ == BoxType::Number) {
                if (boxType_ == BoxType::For) {
                    complitionValue++;
                }
            } 
        }
        if (overlapsAfterMove(-50, 0, box->getBody())) {
            if (box->boxType_ == BoxType::Value) {
                if (boxType_ == BoxType::Assignment) {
                    complitionValue++;   
                }
            }
        }
    }
    // std::cout << complitionValue;
    // std::cout << complitionValue;
    if (complitionMax == complitionValue) {
        // std::cout << complitionValue;
        return event;
    }

    switch (boxType_) {
        case BoxType::Assignment:
            return EventType::NIsNotFive;
        case BoxType::For:
            return EventType::NIsNotFive;
        default :
            return EventType::None;
    }

}

void Body::changeText(const std::string& text) {
    text_ = text;
}

const BoxType& Box::getBoxType() const {
    return boxType_;
}

