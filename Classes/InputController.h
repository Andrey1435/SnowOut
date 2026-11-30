#ifndef INPUT_CONTROLLER_H
#define INPUT_CONTROLLER_H

#include <set>
#include "cocos2d.h"

enum class Key
{
    Left, Right, Up, Down, Run, Action, Pause,
    Debug1, Debug2, Debug3, Debug4, Debug5, Debug6, Debug7, Debug8,
    CameraLeft, CameraRight, CameraUp, CameraDown, DebugHint,
    Unmapped
};

class InputController : public cocos2d::Ref
{
public:
    void attach(cocos2d::Node* owner);
    bool isDown(Key key) const;
    bool wasPressed(Key key) const;
    void endFrame();
    void reset();

private:
    using KeyCode = cocos2d::EventKeyboard::KeyCode;
    static Key mapKey(KeyCode keyCode);
    void onKeyPressed(KeyCode keyCode, cocos2d::Event* event);
    void onKeyReleased(KeyCode keyCode, cocos2d::Event* event);

    std::set<KeyCode> _down;
    std::set<Key> _pressedThisFrame;
};

#endif
