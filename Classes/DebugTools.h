#ifndef DEBUG_TOOLS_H
#define DEBUG_TOOLS_H

#include <set>
#include "cocos2d.h"

USING_NS_CC;
using namespace std;

class CameraController;

class DebugTools : public Node
{
public:
    static DebugTools* create(Scene* scene, CameraController* camera, Rect worldBounds);
    virtual void update(float dt) override;
    void pause() override;

private:
    bool init(Scene* scene, CameraController* camera, Rect worldBounds);
    void onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event);
    void onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event);
    void togglePhysicsDraw();
    void toggleFreeCamera();
    bool isDown(EventKeyboard::KeyCode keyCode) const;

    Scene* _scene = nullptr;
    CameraController* _camera = nullptr;
    Rect _worldBounds;
    Node* _freeTarget = nullptr;
    Node* _previousTarget = nullptr;
    set<EventKeyboard::KeyCode> _down;
    bool _physicsDraw = false;
    bool _freeCamera = false;
};

#endif
