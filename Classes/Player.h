#ifndef PLAYER_H
#define PLAYER_H

#include "cocos2d.h"
#include "Config.h"

class InputController;

class Player : public cocos2d::Node
{
public:
    CREATE_FUNC(Player);
    void updateMovement(float dt, const InputController& input, cocos2d::PhysicsWorld& world);
    float energyRatio() const;
    void setGear(bool axe, bool crampons);

private:
    enum class Movement { Idle, Walk, Run, JumpStart, Airborne, Falling, Land };

    bool init() override;
    int groundCategory(cocos2d::PhysicsWorld& world) const;
    const char* gearSet() const;
    Movement updateVerticalMovement(float dt, bool jumpPressed, bool hasSupport,
                                    cocos2d::Vec2& velocity, Movement groundMovement);
    void setMovementAnimation(Movement movement, bool refresh = false);

    cocos2d::Sprite* _sprite = nullptr;
    Movement _movement = Movement::Idle;
    bool _running = false;
    bool _grounded = false;
    bool _hasAxe = false;
    bool _hasCrampons = false;
    float _poseTime = 0.0f;
    float _airPeakY = 0.0f;
    float _energy = Config::ENERGY_MAX;
    float _regenDelay = 0.0f;
};

#endif
