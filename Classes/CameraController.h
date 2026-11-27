#ifndef CAMERA_CONTROLLER_H
#define CAMERA_CONTROLLER_H

#include "cocos2d.h"

USING_NS_CC;

class CameraController
{
public:
    CameraController(Camera* cam);

    void update(float dt);
    void snapTo();
    void setTarget(Node* target);
    Node* getTarget() const { return _target; }
    void setBounds(Rect bounds) { _bounds = bounds; }
    Vec2 getViewOrigin() const;

private:
    void updateLookAhead();
    Vec2 clampToBounds(Vec2 center) const;

    Camera* _cam = nullptr;
    Node* _target = nullptr;
    Rect _bounds;
    Vec2 _lookAhead;
    Vec2 _lastTargetPos;
};

#endif
