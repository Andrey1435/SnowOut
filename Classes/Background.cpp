#include "Background.h"
#include "Assets.h"
#include "Config.h"

USING_NS_CC;

bool Background::init()
{
    if (!Node::init()) return false;

    for (int layer = 0; layer < 2; layer++)
    {
        _sky[layer] = addSprite(Assets::BG_SKY[0]);
        for (int copy = 0; copy < 2; copy++)
            _mountains[layer][copy] = addSprite(Assets::BG_MOUNTAINS[0]);
    }

    setZone(0, true);
    updateView(Vec2::ZERO);

    return true;
}

void Background::setZone(int zone, bool instant)
{
    if (zone == _zone) return;
    _zone = zone;

    int back = _front;
    _front = 1 - _front;

    setupLayer(back, -1, 0);
    setupLayer(_front, zone, 2);

    if (instant)
    {
        hideLayer(back);
        return;
    }

    _sky[_front]->setOpacity(0);
    _sky[_front]->runAction(Sequence::create(
        FadeIn::create(Config::BG_FADE_TIME),
        CallFunc::create([this, back]() { hideLayer(back); }),
        nullptr));

    for (int copy = 0; copy < 2; copy++)
    {
        _mountains[_front][copy]->setOpacity(0);
        _mountains[_front][copy]->runAction(FadeIn::create(Config::BG_FADE_TIME));
    }
}

void Background::updateView(Vec2 viewOrigin)
{
    setPosition(viewOrigin);

    float offset = -floorf(fmodf(viewOrigin.x * Config::BG_PARALLAX, Config::DESIGN_W));

    for (int layer = 0; layer < 2; layer++)
        for (int copy = 0; copy < 2; copy++)
            _mountains[layer][copy]->setPositionX(offset + Config::DESIGN_W * copy);
}

Sprite* Background::addSprite(const char* path)
{
    auto sprite = Sprite::create(path);
    sprite->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
    sprite->setVisible(false);
    addChild(sprite);
    return sprite;
}

void Background::setupLayer(int layer, int zone, int zOrder)
{
    Sprite* sprites[] = { _sky[layer], _mountains[layer][0], _mountains[layer][1] };

    for (auto sprite : sprites)
    {
        sprite->stopAllActions();
        sprite->setOpacity(255);
    }

    _sky[layer]->setLocalZOrder(zOrder);
    _mountains[layer][0]->setLocalZOrder(zOrder + 1);
    _mountains[layer][1]->setLocalZOrder(zOrder + 1);

    if (zone < 0) return;

    _sky[layer]->setTexture(Assets::BG_SKY[zone]);
    _mountains[layer][0]->setTexture(Assets::BG_MOUNTAINS[zone]);
    _mountains[layer][1]->setTexture(Assets::BG_MOUNTAINS[zone]);

    for (auto sprite : sprites)
        sprite->setVisible(true);
}

void Background::hideLayer(int layer)
{
    _sky[layer]->setVisible(false);
    _mountains[layer][0]->setVisible(false);
    _mountains[layer][1]->setVisible(false);
}
