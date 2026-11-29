#include "Platform.h"
#include "Assets.h"
#include "Config.h"

USING_NS_CC;

Platform* Platform::create(Vec2 leftBottom, int tiles, PlatformType type)
{
    auto platform = new Platform();
    if (platform->init(leftBottom, tiles, type))
    {
        platform->autorelease();
        return platform;
    }
    delete platform;
    return nullptr;
}

bool Platform::init(Vec2 leftBottom, int tiles, PlatformType type)
{
    if (!Node::init()) return false;

    _type = type;
    _tiles = tiles;

    setPosition(leftBottom);
    setContentSize(Size(Config::PLATFORM_TILE_W * tiles, Config::PLATFORM_TILE_H));
    setTag(static_cast<int>(type));

    addSprites();
    addBody();

    return true;
}

void Platform::addSprites()
{
    const bool isIce = _type == PlatformType::Ice;
    const char* path = isIce ? Assets::PLATFORM_ICE : Assets::PLATFORM_ROCK;
    const float topPadding = isIce ? Config::ICE_SPRITE_TOP_PADDING : Config::ROCK_SPRITE_TOP_PADDING;

    for (int i = 0; i < _tiles; i++)
    {
        auto sprite = Sprite::create(path);
        sprite->setScale(Config::PLATFORM_SCALE);
        sprite->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
        sprite->setPosition(Config::PLATFORM_TILE_W * i, topPadding * Config::PLATFORM_SCALE);
        addChild(sprite);
    }
}

void Platform::addBody()
{
    auto body = PhysicsBody::createBox(getContentSize(), PhysicsMaterial(1, 0, 0));
    body->setDynamic(false);
    body->setCategoryBitmask(_type == PlatformType::Ice ? CAT_ICE : CAT_GROUND);
    body->setCollisionBitmask(CAT_PLAYER);
    setPhysicsBody(body);
}
