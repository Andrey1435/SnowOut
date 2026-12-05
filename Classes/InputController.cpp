#include "InputController.h"
#include <algorithm>

void InputController::attach(cocos2d::Node* owner)
{
    auto listener = cocos2d::EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(InputController::onKeyPressed, this);
    listener->onKeyReleased = CC_CALLBACK_2(InputController::onKeyReleased, this);
    owner->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, owner);
}

Key InputController::mapKey(KeyCode keyCode)
{
    switch (keyCode)
    {
    case KeyCode::KEY_A: return Key::Left;
    case KeyCode::KEY_D: return Key::Right;
    case KeyCode::KEY_W: return Key::Up;
    case KeyCode::KEY_S: return Key::Down;
    case KeyCode::KEY_LEFT_SHIFT:
    case KeyCode::KEY_RIGHT_SHIFT: return Key::Run;
    case KeyCode::KEY_E: return Key::Action;
    case KeyCode::KEY_ESCAPE: return Key::Pause;
    case KeyCode::KEY_H: return Key::Help;
    default: return Key::Unmapped;
    }
}

bool InputController::isDown(Key key) const
{
    return std::any_of(_down.begin(), _down.end(), [key](KeyCode keyCode) {
        return mapKey(keyCode) == key;
    });
}

bool InputController::wasPressed(Key key) const
{
    return _pressedThisFrame.count(key) != 0;
}

void InputController::endFrame()
{
    _pressedThisFrame.clear();
}

void InputController::reset()
{
    _down.clear();
    endFrame();
}

void InputController::onKeyPressed(KeyCode keyCode, cocos2d::Event*)
{
    const Key key = mapKey(keyCode);
    if (key == Key::Unmapped) return;

    const bool wasDown = isDown(key);
    _down.insert(keyCode);
    if (wasDown) return;

    _pressedThisFrame.insert(key);
}

void InputController::onKeyReleased(KeyCode keyCode, cocos2d::Event*)
{
    _down.erase(keyCode);
}