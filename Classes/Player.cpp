#include "Player.h"
#include "Assets.h"
#include "InputController.h"
#include <algorithm>
#include <cmath>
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

void Player::updateMovement(float dt, const InputController& input, PhysicsWorld& world)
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
    const Movement groundMovement = direction == 0 ? Movement::Idle
        : (_running ? Movement::Run : Movement::Walk);
    const auto movement = updateVerticalMovement(dt, input.wasPressed(Key::Up), world,
                                                 velocity, groundMovement);
    body->setVelocity(velocity);

    if (_sprite && direction != 0) _sprite->setFlippedX(direction < 0);
    setMovementAnimation(movement);
}

bool Player::hasGroundSupport(PhysicsWorld& world) const
{
    const auto feet = getPosition();
    const auto halfWidth = Config::PLAYER_BODY_W / 2;
    for (const float offset : {-halfWidth, halfWidth})
    {
        bool supported = false;
        world.rayCast([&supported](PhysicsWorld&, const PhysicsRayCastInfo& hit, void*) {
            const int category = hit.shape->getCategoryBitmask();
            supported = hit.normal.y > 0.0f && (category & (CAT_GROUND | CAT_ICE | CAT_WALL));
            return !supported;
        }, feet + Vec2(offset, Config::GROUND_PROBE_START),
           feet + Vec2(offset, -Config::GROUND_PROBE_DEPTH), nullptr);
        if (supported) return true;
    }
    return false;
}

Player::Movement Player::updateVerticalMovement(float dt, bool jumpPressed, PhysicsWorld& world,
                                                Vec2& velocity, Movement groundMovement)
{
    const bool wasGrounded = _grounded;
    _grounded = std::abs(velocity.y) <= Config::GROUNDED_VERTICAL_SPEED && hasGroundSupport(world);
    _poseTime = std::max(0.0f, _poseTime - dt);

    if (_grounded)
    {
        if (jumpPressed)
        {
            _grounded = false;
            velocity.y = Config::JUMP_SPEED;
            _airPeakY = getPositionY();
            _poseTime = Config::JUMP_START_TIME;
            return Movement::JumpStart;
        }

        if (!wasGrounded)
            _poseTime = Config::LAND_TIME;
        else
            _airPeakY = getPositionY();
        return _poseTime > 0.0f ? Movement::Land : groundMovement;
    }

    _airPeakY = std::max(_airPeakY, getPositionY());
    if (_movement == Movement::JumpStart)
        return _poseTime > 0.0f ? Movement::JumpStart : Movement::Airborne;
    return _movement == Movement::Airborne ? Movement::Airborne : Movement::Falling;
}

float Player::energyRatio() const
{
    return _energy / Config::ENERGY_MAX;
}

void Player::setMovementAnimation(Movement movement)
{
    if (_movement == movement) return;
    _movement = movement;
    if (!_sprite) return;
    _sprite->stopAllActions();

    if (movement == Movement::Walk || movement == Movement::Run)
    {
        const char* name = movement == Movement::Run ? "run" : "walk";
        if (auto animation = PlayerAnimations::get(Assets::PLAYER_SET_BASE, name))
        {
            _sprite->runAction(RepeatForever::create(Animate::create(animation)));
            return;
        }
    }

    const char* pose = "idle";
    switch (movement)
    {
    case Movement::JumpStart: pose = "jump_1"; break;
    case Movement::Airborne: pose = "jump_2"; break;
    case Movement::Falling: pose = "jump"; break;
    case Movement::Land: pose = "jump_3"; break;
    default: break;
    }

    auto frame = PlayerAnimations::frame(Assets::PLAYER_SET_BASE, pose);
    if (!frame && movement != Movement::Idle)
        frame = PlayerAnimations::frame(Assets::PLAYER_SET_BASE, "idle");
    if (frame) _sprite->setSpriteFrame(frame);
}
