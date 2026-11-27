#include "CameraController.h"
#include "Config.h"

USING_NS_CC;

static const Vec2 HALF_VIEW(Config::DESIGN_W / 2, Config::DESIGN_H / 2);

CameraController::CameraController(Camera* cam)
{
    _cam = cam;
}

void CameraController::update(float dt)
{
    if (!_target) return;

    updateLookAhead();

    Vec2 desired = clampToBounds(_target->getPosition() + _lookAhead);
    float step = clampf(Config::CAMERA_LERP * dt, 0, 1);
    Vec2 current = _cam->getPosition();
    _cam->setPosition(current.lerp(desired, step));
}

void CameraController::snapTo()
{
    if (!_target) return;

    _lookAhead = Vec2::ZERO;
    _lastTargetPos = _target->getPosition();
    _cam->setPosition(clampToBounds(_target->getPosition()));
}

void CameraController::setTarget(Node* target)
{
    _target = target;
    _lookAhead = Vec2::ZERO;
    if (_target) _lastTargetPos = _target->getPosition();
}

Vec2 CameraController::getViewOrigin() const
{
    return _cam->getPosition() - HALF_VIEW;
}

void CameraController::updateLookAhead()
{
    float moveX = _target->getPosition().x - _lastTargetPos.x;
    if (moveX > Config::CAMERA_MOVE_THRESHOLD) _lookAhead.x = Config::CAMERA_LOOK_AHEAD_X;
    if (moveX < -Config::CAMERA_MOVE_THRESHOLD) _lookAhead.x = -Config::CAMERA_LOOK_AHEAD_X;
    _lastTargetPos = _target->getPosition();
}

Vec2 CameraController::clampToBounds(Vec2 center) const
{
    Vec2 minCenter = _bounds.origin + HALF_VIEW;
    Vec2 maxCenter = Vec2(_bounds.getMaxX(), _bounds.getMaxY()) - HALF_VIEW;
    return center.getClampPoint(minCenter, maxCenter);
}
