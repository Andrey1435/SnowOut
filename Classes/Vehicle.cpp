#include "Vehicle.h"
#include "Assets.h"
#include "Config.h"
#include <cmath>
#include <set>

USING_NS_CC;

static Sprite* loadVehicleSprite(const char* path)
{
    auto files = FileUtils::getInstance();
    const bool notify = files->isPopupNotify();
    files->setPopupNotify(false);
    const bool exists = files->isFileExist(path);
    files->setPopupNotify(notify);
    if (exists)
    {
        if (auto sprite = Sprite::create(path)) return sprite;
    }

    static std::set<std::string> loggedPaths;
    if (loggedPaths.insert(path).second) CCLOG("Vehicle sprite unavailable: %s", path);
    return nullptr;
}

bool Vehicle::init()
{
    if (!Node::init()) return false;

    addHeadlight();
    _wheels[0] = addWheel(Config::CAR_REAR_WHEEL_X);
    _wheels[1] = addWheel(Config::CAR_FRONT_WHEEL_X);
    addBody();
    return true;
}

void Vehicle::addBody()
{
    if (auto body = loadVehicleSprite(Assets::CAR_BODY))
    {
        body->setAnchorPoint(Vec2::ANCHOR_MIDDLE_BOTTOM);
        body->setScale(Config::CAR_SCALE);
        addChild(body);
        return;
    }

    auto body = DrawNode::create();
    const float halfWidth = Config::CAR_BODY_W / 2;
    body->drawSolidRect(Vec2(-halfWidth, Config::CAR_WHEEL_RADIUS),
                        Vec2(halfWidth, Config::CAR_BODY_H), Color4F(0.18f, 0.28f, 0.35f, 1.0f));
    addChild(body);
}

Node* Vehicle::addWheel(float x)
{
    const float radius = Config::CAR_WHEEL_RADIUS;
    auto wheel = loadVehicleSprite(Assets::CAR_WHEEL);
    if (wheel)
    {
        wheel->setScale(Config::WHEEL_SCALE);
        wheel->setPosition(x, radius);
        addChild(wheel, -1);
        return wheel;
    }

    auto wheelFallback = DrawNode::create();
    wheelFallback->drawSolidCircle(Vec2::ZERO, radius, 0.0f, 24, Color4F(0.13f, 0.16f, 0.19f, 1.0f));
    wheelFallback->drawLine(Vec2::ZERO, Vec2(radius, 0), Color4F::WHITE);
    wheelFallback->setPosition(x, radius);
    addChild(wheelFallback, -1);
    return wheelFallback;
}

void Vehicle::addHeadlight()
{
    const Vec2 origin(Config::CAR_HEADLIGHT_X, Config::CAR_HEADLIGHT_Y);
    if (auto headlight = loadVehicleSprite(Assets::CAR_HEADLIGHT))
    {
        headlight->setBlendFunc(BlendFunc::ADDITIVE);
        headlight->setOpacity(Config::CAR_HEADLIGHT_OPACITY);
        headlight->setAnchorPoint(Vec2::ANCHOR_MIDDLE_LEFT);
        headlight->setScale(Config::CAR_SCALE);
        headlight->setPosition(origin);
        addChild(headlight, -2);
        return;
    }

    auto cone = DrawNode::create();
    const float halfHeight = Config::CAR_HEADLIGHT_H / 2;
    const float opacity = Config::CAR_HEADLIGHT_OPACITY / 255.0f;
    cone->setBlendFunc(BlendFunc::ADDITIVE);
    cone->drawTriangle(Vec2::ZERO, Vec2(Config::CAR_HEADLIGHT_W, -halfHeight),
                       Vec2(Config::CAR_HEADLIGHT_W, halfHeight), Color4F(0.62f, 0.82f, 1.0f, opacity));
    cone->setPosition(origin);
    addChild(cone, -2);
}

void Vehicle::placeAt(Vec2 position, int lane)
{
    _state = VehicleState::Parked;
    _speed = 0.0f;
    _lane = lane;
    setPosition(position);
    for (auto wheel : _wheels) wheel->setRotation(0.0f);
}

void Vehicle::startDriving(float speed)
{
    _state = VehicleState::Driving;
    _speed = speed;
}

void Vehicle::stop()
{
    _state = VehicleState::Stopped;
    _speed = 0.0f;
}

void Vehicle::update(float dt)
{
    if (_state != VehicleState::Driving) return;

    const float distance = _speed * dt;
    setPositionX(getPositionX() + distance);
    const float angle = CC_RADIANS_TO_DEGREES(distance / Config::CAR_WHEEL_RADIUS);
    for (auto wheel : _wheels)
        wheel->setRotation(std::fmod(wheel->getRotation() + angle, 360.0f));
}

int Vehicle::getLane() const
{
    return _lane;
}
