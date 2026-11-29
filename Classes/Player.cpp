#include "Player.h"
#include "Assets.h"
#include "InputController.h"
#include <algorithm>
#include "PlayerAnimations.h"

USING_NS_CC;

bool Player::init()
{
    if (!Node::init()) return false;

    const Size bodySize(Config::PLAYER_BODY_W, Config::PLAYER_BODY_H);
    auto body = PhysicsBody::createBox(bodySize, PhysicsMaterial(1, 0, 0),
                                      Vec2(0, bodySize.height / 2));
    body->setRotationEnable(false);
    body->setCategoryBitmask(CAT_PLAYER);
    body->setCollisionBitmask(CAT_GROUND | CAT_ICE | CAT_WALL);
    setPhysicsBody(body);

    if (auto frame = PlayerAnimations::frame(Assets::PLAYER_SET_BASE, "idle"))
    {
        _sprite = Sprite::createWithSpriteFrame(frame);
        _sprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE_BOTTOM);
        _sprite->setScale(Config::PLAYER_SCALE);
        addChild(_sprite);
    }
    else
    {
        auto placeholder = DrawNode::create();
        placeholder->drawSolidRect(Vec2(-bodySize.width / 2, 0),
                                   Vec2(bodySize.width / 2, bodySize.height),
                                   Color4F::WHITE);
        addChild(placeholder);
    }

    return true;
}

void Player::updateMovement(float dt, const InputController& input)
{
    const int direction = static_cast<int>(input.isDown(Key::Right))
                        - static_cast<int>(input.isDown(Key::Left));
    _running = direction != 0 && input.isDown(Key::Run)
        && (_running ? _energy > 0.0f : _energy >= Config::ENERGY_MIN_TO_RUN);

    if (_running)
    {
        _energy = std::max(0.0f, _energy - Config::ENERGY_DRAIN * dt);
        _regenDelay = Config::ENERGY_REGEN_DELAY;
        _running = _energy > 0.0f;
    }
    else
    {
        const float waiting = std::min(dt, _regenDelay);
        _regenDelay -= waiting;
        _energy = std::min(Config::ENERGY_MAX, _energy + Config::ENERGY_REGEN * (dt - waiting));
    }

    auto body = getPhysicsBody();
    auto velocity = body->getVelocity();
    velocity.x = direction * (_running ? Config::RUN_SPEED : Config::WALK_SPEED);
    body->setVelocity(velocity);

    if (_sprite && direction != 0) _sprite->setFlippedX(direction < 0);
    if (direction == 0) setMovementAnimation(Movement::Idle);
    else setMovementAnimation(_running ? Movement::Run : Movement::Walk);
}

float Player::energyRatio() const
{
    return _energy / Config::ENERGY_MAX;
}

void Player::setMovementAnimation(Movement movement)
{
    if (!_sprite || _movement == movement) return;
    _movement = movement;
    _sprite->stopAllActions();

    if (movement != Movement::Idle)
    {
        const char* name = movement == Movement::Run ? "run" : "walk";
        if (auto animation = PlayerAnimations::get(Assets::PLAYER_SET_BASE, name))
        {
            _sprite->runAction(RepeatForever::create(Animate::create(animation)));
            return;
        }
    }

    if (auto frame = PlayerAnimations::frame(Assets::PLAYER_SET_BASE, "idle"))
        _sprite->setSpriteFrame(frame);
}
