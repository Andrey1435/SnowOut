#ifndef DEBUG_TOOLS_H
#define DEBUG_TOOLS_H

#include "cocos2d.h"
#include <functional>

USING_NS_CC;

class CameraController;
class InputController;
class Player;

class DebugTools : public Node
{
public:
    static DebugTools* create(Scene* scene, CameraController* camera, Rect worldBounds, const InputController* input, Player* player);
    virtual void update(float dt) override;
    void stopFreeCamera();
    std::function<void()> onStartDriving;

private:
    bool init(Scene* scene, CameraController* camera, Rect worldBounds, const InputController* input, Player* player);
    void togglePhysicsDraw();
    void toggleFreeCamera();
    void updateCoordinates();

    Scene* _scene = nullptr;
    Label* _coordinates = nullptr;
    Vec2 _mouse;
    bool _mouseSeen = false;
    CameraController* _camera = nullptr;
    Rect _worldBounds;
    Node* _freeTarget = nullptr;
    Node* _previousTarget = nullptr;
    const InputController* _input = nullptr;
    Player* _player = nullptr;
    bool _physicsDraw = false;
    bool _freeCamera = false;
};

#endif
