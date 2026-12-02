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
    float topPadding = isIce ? Config::ICE_SPRITE_TOP_PADDING : Config::ROCK_SPRITE_TOP_PADDING;
    if (_type == PlatformType::Tunnel)
    {
        path = Assets::TUNNEL_WALL;
        topPadding = 0;
    }
    auto files = FileUtils::getInstance();
    const bool notify = files->isPopupNotify();
    files->setPopupNotify(false);
    const auto resolvedPath = files->fullPathForFilename(path);
    files->setPopupNotify(notify);
    auto texture = resolvedPath.empty() ? nullptr : Director::getInstance()->getTextureCache()->addImage(resolvedPath);
    if (!texture)
    {
        static bool missingLogged[2] = {};
        if (!missingLogged[isIce])
        {
            CCLOG("Platform sprite unavailable: %s", path);
            missingLogged[isIce] = true;
        }

        auto fallback = DrawNode::create();
        const auto size = getContentSize();
        const auto color = isIce ? Color4F(0.58f, 0.82f, 0.95f, 1.0f) : Color4F(0.25f, 0.29f, 0.33f, 1.0f);
        fallback->drawSolidRect(Vec2::ZERO, Vec2(size.width, size.height), color);
        addChild(fallback);
        return;
    }

    for (int i = 0; i < _tiles; i++)
    {
        auto sprite = Sprite::createWithTexture(texture);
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
