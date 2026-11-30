#include "DebugTools.h"
#include "CameraController.h"
#include "Config.h"
#include "InputController.h"
#include "Player.h"

USING_NS_CC;

DebugTools* DebugTools::create(Scene* scene, CameraController* camera, Rect worldBounds, const InputController* input, Player* player)
{
    auto tools = new DebugTools();
    if (tools->init(scene, camera, worldBounds, input, player))
    {
        tools->autorelease();
        return tools;
    }
    delete tools;
    return nullptr;
}

bool DebugTools::init(Scene* scene, CameraController* camera, Rect worldBounds, const InputController* input, Player* player)
{
    if (!Node::init()) return false;

    _scene = scene;
    _camera = camera;
    _worldBounds = worldBounds;
    _input = input;
    _player = player;

    _freeTarget = Node::create();
    addChild(_freeTarget);

    return true;
}

void DebugTools::update(float dt)
{
    if (_input->wasPressed(Key::Debug1)) togglePhysicsDraw();
    if (_input->wasPressed(Key::Debug2)) toggleFreeCamera();
    if (_player && _input->wasPressed(Key::Debug3)) _player->setGear(true, true);
    if (_input->wasPressed(Key::Debug4) && onStartDriving) onStartDriving();
    if (!_freeCamera) return;

    Vec2 direction;
    if (_input->isDown(Key::CameraLeft)) direction.x -= 1;
    if (_input->isDown(Key::CameraRight)) direction.x += 1;
    if (_input->isDown(Key::CameraDown)) direction.y -= 1;
    if (_input->isDown(Key::CameraUp)) direction.y += 1;

    Vec2 halfView(Config::DESIGN_W / 2, Config::DESIGN_H / 2);
    Vec2 minPos = _worldBounds.origin + halfView;
    Vec2 maxPos = Vec2(_worldBounds.getMaxX(), _worldBounds.getMaxY()) - halfView;
    Vec2 position = _freeTarget->getPosition() + direction * Config::DEBUG_CAMERA_SPEED * dt;
    _freeTarget->setPosition(position.getClampPoint(minPos, maxPos));
}

void DebugTools::stopFreeCamera()
{
    if (_freeCamera) toggleFreeCamera();
}

void DebugTools::togglePhysicsDraw()
{
    _physicsDraw = !_physicsDraw;
    int mask = _physicsDraw ? PhysicsWorld::DEBUGDRAW_ALL : PhysicsWorld::DEBUGDRAW_NONE;
    _scene->getPhysicsWorld()->setDebugDrawMask(mask);
}

void DebugTools::toggleFreeCamera()
{
    _freeCamera = !_freeCamera;
    if (_freeCamera)
    {
        _previousTarget = _camera->getTarget();
        _freeTarget->setPosition(_camera->getViewOrigin() + Vec2(Config::DESIGN_W / 2, Config::DESIGN_H / 2));
        _camera->setTarget(_freeTarget);
    }
    else
    {
        _camera->setTarget(_previousTarget);
        _camera->snapTo();
    }
}
