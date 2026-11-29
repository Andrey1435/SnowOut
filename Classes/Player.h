#ifndef PLAYER_H
#define PLAYER_H

#include "cocos2d.h"
#include "Config.h"

class InputController;

class Player : public cocos2d::Node
{
public:
    CREATE_FUNC(Player);
    void updateMovement(float dt, const InputController& input);
    float energyRatio() const;

private:
    enum class Movement { Idle, Walk, Run };

    bool init() override;
    void setMovementAnimation(Movement movement);

    cocos2d::Sprite* _sprite = nullptr;
    Movement _movement = Movement::Idle;
    bool _running = false;
    float _energy = Config::ENERGY_MAX;
    float _regenDelay = 0.0f;
};

#endif
