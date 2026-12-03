#include "Wall.h"
#include <algorithm>
#include "Config.h"

USING_NS_CC;

Wall* Wall::create(Vec2 leftBottom, Size size, const char* texture, float spriteOffsetX)
{
    auto wall = new Wall();
    if (wall->init(leftBottom, size, texture, spriteOffsetX))
    {
        wall->autorelease();
        return wall;
    }
    delete wall;
    return nullptr;
}

bool Wall::init(Vec2 leftBottom, Size size, const char* texture, float spriteOffsetX)
{
    if (!Node::init()) return false;

    setPosition(leftBottom);
    setContentSize(size);

    addSprite(size, texture, spriteOffsetX);
    addBody(size);

    return true;
}

void Wall::addSprite(Size size, const char* texture, float spriteOffsetX)
{
    if (!FileUtils::getInstance()->isFileExist(texture)) return;

    auto sprite = Sprite::create(texture);
    Size full = sprite->getContentSize();
    float shownHeight = std::min(size.height, full.height);

    sprite->setTextureRect(Rect(0, full.height - shownHeight, full.width, shownHeight));
    sprite->setScaleY(size.height / shownHeight);
    sprite->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
    sprite->setPosition(spriteOffsetX, 0);
    addChild(sprite);
}

void Wall::addBody(Size size)
{
    auto body = PhysicsBody::createBox(size, PhysicsMaterial(1, 0, 0));
    body->setDynamic(false);
    body->setCategoryBitmask(CAT_GROUND);
    body->setCollisionBitmask(CAT_PLAYER);
    setPhysicsBody(body);
}
