#include "DebugTools.h"
#include "Assets.h"
#include "CameraController.h"
#include "Config.h"
#include "InputController.h"
#include "Player.h"

USING_NS_CC;
using namespace std;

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

    _coordinates = Label::createWithTTF("", Assets::FONT, Config::DEBUG_LABEL_FONT);
    _coordinates->enableOutline(Color4B::BLACK, 3);
    _coordinates->setGlobalZOrder(Config::DEBUG_LABEL_Z);
    _coordinates->setVisible(false);
    addChild(_coordinates);

    auto mouse = EventListenerMouse::create();
    mouse->onMouseMove = [this](EventMouse* event) {
        _mouse = Vec2(event->getCursorX(), event->getCursorY());
        _mouseSeen = true;
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(mouse, this);

    return true;
}

void DebugTools::updateCoordinates()
{
    if (!_mouseSeen) return;

    Vec2 world = _camera->getViewOrigin() + _mouse;
    _coordinates->setString("x " + to_string((int)world.x) + "  y " + to_string((int)world.y));
    _coordinates->setVisible(true);

    bool nearRight = _mouse.x > Config::DESIGN_W - Config::DEBUG_LABEL_FLIP_X;
    _coordinates->setAnchorPoint(nearRight ? Vec2::ANCHOR_BOTTOM_RIGHT : Vec2::ANCHOR_BOTTOM_LEFT);
    float offset = Config::DEBUG_LABEL_OFFSET;
    _coordinates->setPosition(world + Vec2(nearRight ? -offset : offset, offset));
}

void DebugTools::update(float dt)
{
    updateCoordinates();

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
