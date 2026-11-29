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

private:
    enum class Movement { Idle, Walk, Run, JumpStart, Airborne, Falling, Land };

    bool init() override;
    bool hasGroundSupport(cocos2d::PhysicsWorld& world) const;
    Movement updateVerticalMovement(float dt, bool jumpPressed, cocos2d::PhysicsWorld& world,
                                    cocos2d::Vec2& velocity, Movement groundMovement);
    void setMovementAnimation(Movement movement);

    cocos2d::Sprite* _sprite = nullptr;
    Movement _movement = Movement::Idle;
    bool _running = false;
    bool _grounded = false;
    float _poseTime = 0.0f;
    float _airPeakY = 0.0f;
    float _energy = Config::ENERGY_MAX;
    float _regenDelay = 0.0f;
};

#endif
