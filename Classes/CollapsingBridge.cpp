#include "CollapsingBridge.h"
#include "Assets.h"
#include "Config.h"
#include "SoundManager.h"

USING_NS_CC;

CollapsingBridge* CollapsingBridge::create(Vec2 leftTop, int planks)
{
    auto bridge = new CollapsingBridge();
    if (bridge->init(leftTop, planks))
    {
        bridge->autorelease();
        return bridge;
    }
    delete bridge;
    return nullptr;
}

bool CollapsingBridge::init(Vec2 leftTop, int planks)
{
    if (!Node::init()) return false;

    setPosition(leftTop);

    for (int i = 0; i < planks; i++) addPlank(i);

    if (!_planks.empty())
    {
        Size size = _planks[0]->getBoundingBox().size;
        _area = Rect(leftTop.x, leftTop.y - size.height, size.width * planks, size.height);
    }

    return true;
}

void CollapsingBridge::addPlank(int index)
{
    auto plank = Sprite::create(Assets::BRIDGE_PLANK);
    if (!plank) return;

    plank->setScale(Config::PLANK_SCALE);
    plank->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    plank->setPosition(index * plank->getContentSize().width * Config::PLANK_SCALE, 0);

    auto body = PhysicsBody::createBox(plank->getContentSize(), PhysicsMaterial(1, 0, 0));
    body->setDynamic(false);
    body->setCategoryBitmask(CAT_GROUND);
    body->setCollisionBitmask(CAT_PLAYER);
    plank->setPhysicsBody(body);

    addChild(plank);
    _planks.push_back(plank);
}

void CollapsingBridge::reset()
{
    _state = State::Intact;
    _timer = 0;
    _nextPlank = 0;

    for (int i = 0; i < (int)_planks.size(); i++)
    {
        auto plank = _planks[i];
        plank->stopAllActions();
        plank->setPosition(i * plank->getContentSize().width * Config::PLANK_SCALE, 0);
        plank->setRotation(0);
        plank->setOpacity(255);
        plank->getPhysicsBody()->setEnabled(true);
    }
}

void CollapsingBridge::update(float dt, const Rect& feetRect)
{
    if (_state == State::Intact && _area.intersectsRect(feetRect))
    {
        _state = State::Triggered;
        _timer = Config::BRIDGE_COLLAPSE_DELAY;
    }
    else if (_state == State::Triggered)
    {
        _timer -= dt;
        if (_timer > 0) return;

        _state = State::Collapsing;
        _timer = 0;
        SoundManager::getInstance().playSfx(Assets::SFX_BRIDGE);
    }
    else if (_state == State::Collapsing)
    {
        _timer -= dt;
        if (_timer > 0) return;

        dropPlank(_nextPlank);
        _nextPlank++;
        _timer = Config::BRIDGE_PLANK_INTERVAL;
        if (_nextPlank >= (int)_planks.size()) _state = State::Collapsed;
    }
}

void CollapsingBridge::dropPlank(int index)
{
    auto plank = _planks[index];
    plank->getPhysicsBody()->setEnabled(false);

    float angle = random(-Config::BRIDGE_FALL_ROTATION, Config::BRIDGE_FALL_ROTATION);
    auto fall = EaseIn::create(MoveBy::create(Config::BRIDGE_FALL_TIME, Vec2(0, -Config::BRIDGE_FALL_DISTANCE)), 2);
    plank->runAction(Spawn::create(fall, RotateBy::create(Config::BRIDGE_FALL_TIME, angle), FadeOut::create(Config::BRIDGE_FALL_TIME), nullptr));
}
