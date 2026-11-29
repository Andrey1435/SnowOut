#include "Player.h"
#include "Assets.h"
#include "Config.h"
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
        auto sprite = Sprite::createWithSpriteFrame(frame);
        sprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE_BOTTOM);
        sprite->setScale(Config::PLAYER_SCALE);
        addChild(sprite);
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
