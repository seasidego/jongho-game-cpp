#pragma once
#include "raylib.h"
#include <cmath>
#include <vector>
#include <string>

enum class BodyType {
    CanBePushed,
    CannotBePushed,
    CanGoThrough
};

class Body {
public:    
    float x_ = 0;
    float y_ = 0;
    float w_ = 0;
    float h_ = 0;
    Color color_ = BLUE;
    mutable float distanceToPlayer_ = 0.0f;
    // const붙이면 벡터에서 안지워 져서 뺀다이
    BodyType bodyType_ = BodyType::CannotBePushed;
    std::string text_;   
    int fontSize_;
    Color textColor_;   
    
    Body(Color color, BodyType bodyType, std::string text = "", int fontSize = 10, Color textColor = BLACK) : 
    color_(color), id_(idCounter_++), bodyType_(bodyType), text_(text), fontSize_(fontSize), textColor_(textColor) {}

    void calculateDistanceToPlayer(const Body& player) const {
        const float dx = (x_ + w_ / 2.0f) - (player.x_ + player.w_ / 2.0f);
        const float dy = (y_ + h_ / 2.0f) - (player.y_ + player.h_ / 2.0f);
        distanceToPlayer_ = std::sqrt(dx * dx + dy * dy);
    }

    bool operator<(const Body& other) const {
        return distanceToPlayer_ < other.distanceToPlayer_;
    }

    bool pushed(const Body& other, int lastPushed);

    void changeText(const std::string& text);

    // const붙이면 벡터에서 안지워 져서 뺀다이
    int id_ = 0;
private:
    inline static int idCounter_ = 0;
    
};

bool isOverlap(const Body& body, float dx, float dy, const Body& other);

// 게임 모든 엔티티(플레이어, 박스 등)의 패런트 클래스
class Entity {
public:
    Entity(Color color, BodyType bodyType, std::string text = "", int fontSize = 10, Color textColor = BLACK) : 
    body_(color, bodyType, text, fontSize, textColor) {}

    void draw() const;
    void drawText() const;
    Body& getBody() { return body_; }
    const Body& getBody() const { return body_; }
protected:
    Body body_;
};

// 유저가 움직일수 있는 엔티티
class Player : public Entity {
public:
    Player(Color color) : Entity(color, BodyType::CanBePushed, "P", 20, BLACK) {
        body_.x_ = 0;
        body_.y_ = 100;
        body_.w_ = 50;
        body_.h_ = 50;
        speed_ = 50;
    }

    void move(const std::vector<Body*>& bodies);
    int lastPushed_ = 0;
private:
    float speed_ = 0;
};

enum class EventType {
    None,
    NEQFive,
    NIsNotFive,
    LoopFiveTime
};

enum class BoxType {
    None,
    Assignment,
    Value,
    Number,
    DisplayValue,
    Printer,
    Printed,
    Key,
    Door,
    For,
    i,
    In,
    Range,
    Five,
    Plus,
    UI
};

// 플레이어가 밀수 있는 엔티티
class Box : public Entity {
public:
    Box(int x, int y, int w, int h, Color color, BodyType bodyType, 
        std::string text = "", int fontSize = 10, Color textColor = BLACK, BoxType boxType = BoxType::None, 
        int value = -1) : 
    Entity(color, bodyType, text, fontSize, textColor), boxType_(boxType), value_(value) {
        body_.x_ = x;
        body_.y_ = y;
        body_.w_ = w;
        body_.h_ = h;
    }

    const BoxType& getBoxType() const;

    EventType checkEvent(const std::vector<Box*>& bodies) const;
private:
    BoxType boxType_ = BoxType::None;
    int value_ = 0;
};
