#ifndef DEBUG_TOOLS_H
#define DEBUG_TOOLS_H

#include "cocos2d.h"

USING_NS_CC;

class CameraController;
class InputController;

class DebugTools : public Node
{
public:
    static DebugTools* create(Scene* scene, CameraController* camera, Rect worldBounds, const InputController* input);
    virtual void update(float dt) override;

private:
    bool init(Scene* scene, CameraController* camera, Rect worldBounds, const InputController* input);
    void togglePhysicsDraw();
    void toggleFreeCamera();

    Scene* _scene = nullptr;
    CameraController* _camera = nullptr;
    Rect _worldBounds;
    Node* _freeTarget = nullptr;
    Node* _previousTarget = nullptr;
    const InputController* _input = nullptr;
    bool _physicsDraw = false;
    bool _freeCamera = false;
};

#endif
