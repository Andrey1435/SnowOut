#include "Icicle.h"
#include "Assets.h"
#include "Config.h"
#include "SoundManager.h"

USING_NS_CC;

Icicle* Icicle::create(Vec2 top, float groundY)
{
    auto icicle = new Icicle();
    if (icicle->init(top, groundY))
    {
        icicle->autorelease();
        return icicle;
    }
    delete icicle;
    return nullptr;
}

bool Icicle::init(Vec2 top, float groundY)
{
    if (!Node::init()) return false;

    _startPos = top;
    _groundY = groundY;
    _triggerRect = Rect(top.x - Config::ICICLE_TRIGGER_HALF_W, groundY, 2 * Config::ICICLE_TRIGGER_HALF_W, top.y - groundY);
    setPosition(top);

    if (FileUtils::getInstance()->isFileExist(Assets::ICICLE))
    {
        _sprite = Sprite::create(Assets::ICICLE);
        _sprite->setScale(Config::ICICLE_SCALE);
        _sprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE_TOP);
        addChild(_sprite);
    }

    return true;
}

void Icicle::reset()
{
    _state = State::Hanging;
    _timer = 0;
    _velocityY = 0;
    setPosition(_startPos);
    if (!_sprite) return;

    _sprite->stopAllActions();
    _sprite->setOpacity(255);
    _sprite->setPositionX(0);
}

void Icicle::update(float dt, const Rect& playerRect)
{
    if (_state == State::Hanging && _triggerRect.intersectsRect(playerRect))
    {
        _state = State::Warning;
        _timer = Config::ICICLE_WARN_TIME;
        SoundManager::getInstance().playSfx(Assets::SFX_ICICLE_CRACK);
    }
    else if (_state == State::Warning) updateWarning(dt);
    else if (_state == State::Falling) updateFalling(dt);
}

Rect Icicle::getHitRect() const
{
    float width = Config::ICICLE_WIDTH * Config::ICICLE_HIT_WIDTH_RATIO;
    Vec2 position = getPosition();
    return Rect(position.x - width / 2, position.y - Config::ICICLE_HEIGHT, width, Config::ICICLE_HEIGHT);
}

void Icicle::updateWarning(float dt)
{
    _timer -= dt;
    if (_sprite)
        _sprite->setPositionX(sin((Config::ICICLE_WARN_TIME - _timer) * Config::ICICLE_SHAKE_SPEED) * Config::ICICLE_SHAKE_X);

    if (_timer > 0) return;

    if (_sprite) _sprite->setPositionX(0);
    _state = State::Falling;
    _velocityY = 0;
}

void Icicle::updateFalling(float dt)
{
    _velocityY += Config::ICICLE_GRAVITY * dt;
    setPositionY(getPositionY() - _velocityY * dt);

    if (getPositionY() - Config::ICICLE_HEIGHT <= _groundY) shatter();
}

void Icicle::shatter()
{
    _state = State::Shattered;
    setPositionY(_groundY + Config::ICICLE_HEIGHT);
    if (_sprite) _sprite->runAction(FadeOut::create(Config::ICICLE_SHATTER_TIME));
}
