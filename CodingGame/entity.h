#pragma once

class Body {
public:    
    float x_ = 0;
    float y_ = 0;
    float w_ = 0;
    float h_ = 0;
    
    Body() : id_(idCounter_++) {}
    
    const int id_ = 0;
private:
    inline static int idCounter_ = 0;
    
};

// 게임 모든 엔티티(플레이어, 박스 등)의 패런트 클래스
class Entity {
public:     
    void draw() const;
    const Body& getBody() const { return body_; }
protected:
    Body body_;
};

// 유저가 움직일수 있는 엔티티
class Player : public Entity {
public:
    Player() {
        body_.x_ = 50;
        body_.y_ = 50;
        body_.w_ = 50;
        body_.h_ = 50;
        speed_ = 0.1f;
    }

    void move();
private:
    float speed_ = 0;
};

// 플레이어가 밀수 있는 엔티티
class Box : public Entity {
public:
    Box(int x, int y, int w, int h) {
        body_.x_ = x;
        body_.y_ = y;
        body_.w_ = w;
        body_.h_ = h;
    }
    
    void pushed(const Body& body);
private:
    
};
