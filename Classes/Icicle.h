#ifndef ICICLE_H
#define ICICLE_H
#include "GameObject.h"

class Icicle : public GameObject
{
public:
    static Icicle* create(Vec2 top, float groundY);
    virtual void reset() override;
    virtual Rect getWorldRect() const override { return getHitRect(); }
    void update(float dt, const Rect& playerRect);
    Rect getHitRect() const;
    bool isFalling() const { return _state == State::Falling; }
private:
    enum class State { Hanging, Warning, Falling, Shattered };
    bool init(Vec2 top, float groundY);
    void updateWarning(float dt);
    void updateFalling(float dt);
    void shatter();
    Sprite* _sprite = nullptr;
    State _state = State::Hanging;
    Vec2 _startPos;
    Rect _triggerRect;
    float _groundY = 0.0f;
    float _timer = 0.0f;
    float _velocityY = 0.0f;
};

#endif