#include "Spikes.h"
#include "Assets.h"
#include "Config.h"
USING_NS_CC;

Spikes* Spikes::create(Vec2 leftBottom, float width)
{
    auto spikes = new Spikes();
    if (spikes->init(leftBottom, width))
    {
        spikes->autorelease();
        return spikes;
    }
    delete spikes;
    return nullptr;
}

bool Spikes::init(Vec2 leftBottom, float width)
{
    if (!Node::init()) return false;

    _width = width;
    setPosition(leftBottom);
    setContentSize(Size(width, Config::SPIKES_HEIGHT));

    if (FileUtils::getInstance()->isFileExist(Assets::SPIKES)) addSprites();

    return true;
}

Rect Spikes::getWorldRect() const
{
    Rect rect = getBoundingBox();
    rect.origin.x += Config::SPIKES_HIT_INSET_X;
    rect.size.width -= 2 * Config::SPIKES_HIT_INSET_X;
    rect.size.height *= Config::SPIKES_HIT_HEIGHT_RATIO;
    return rect;
}

void Spikes::addSprites()
{
    for (float x = 0.0f; x < _width; x += Config::SPIKES_TILE_W)
    {
        auto sprite = Sprite::create(Assets::SPIKES);
        sprite->setScale(Config::SPIKES_SCALE);
        sprite->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
        sprite->setPosition(x, 0);

        float left = _width - x;
        if (left < Config::SPIKES_TILE_W)
            sprite->setTextureRect(Rect(0, 0, left / Config::SPIKES_SCALE, sprite->getContentSize().height));

        addChild(sprite);
    }
}