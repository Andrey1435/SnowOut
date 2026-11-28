#include "DebugTools.h"
#include "CameraController.h"
#include "Config.h"

USING_NS_CC;

DebugTools* DebugTools::create(Scene* scene, CameraController* camera, Rect worldBounds)
{
    auto tools = new DebugTools();
    if (tools->init(scene, camera, worldBounds))
    {
        tools->autorelease();
        return tools;
    }
    delete tools;
    return nullptr;
}

bool DebugTools::init(Scene* scene, CameraController* camera, Rect worldBounds)
{
    if (!Node::init()) return false;

    _scene = scene;
    _camera = camera;
    _worldBounds = worldBounds;

    _freeTarget = Node::create();
    addChild(_freeTarget);

    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(DebugTools::onKeyPressed, this);
    listener->onKeyReleased = CC_CALLBACK_2(DebugTools::onKeyReleased, this);
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);

    scheduleUpdate();
    return true;
}

void DebugTools::pause()
{
    _down.clear();
    Node::pause();
}

void DebugTools::update(float dt)
{
    if (!_freeCamera) return;

    Vec2 direction;
    if (isDown(EventKeyboard::KeyCode::KEY_LEFT_ARROW)) direction.x -= 1;
    if (isDown(EventKeyboard::KeyCode::KEY_RIGHT_ARROW)) direction.x += 1;
    if (isDown(EventKeyboard::KeyCode::KEY_DOWN_ARROW)) direction.y -= 1;
    if (isDown(EventKeyboard::KeyCode::KEY_UP_ARROW)) direction.y += 1;

    Vec2 halfView(Config::DESIGN_W / 2, Config::DESIGN_H / 2);
    Vec2 minPos = _worldBounds.origin + halfView;
    Vec2 maxPos = Vec2(_worldBounds.getMaxX(), _worldBounds.getMaxY()) - halfView;
    Vec2 position = _freeTarget->getPosition() + direction * Config::DEBUG_CAMERA_SPEED * dt;
    _freeTarget->setPosition(position.getClampPoint(minPos, maxPos));
}

void DebugTools::onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event)
{
    _down.insert(keyCode);
    if (keyCode == EventKeyboard::KeyCode::KEY_F1) togglePhysicsDraw();
    if (keyCode == EventKeyboard::KeyCode::KEY_F2) toggleFreeCamera();
}

void DebugTools::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    _down.erase(keyCode);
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

bool DebugTools::isDown(EventKeyboard::KeyCode keyCode) const
{
    return _down.count(keyCode) > 0;
}
