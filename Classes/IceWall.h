#ifndef ICE_WALL_H
#define ICE_WALL_H

#include "GameObject.h"

class IceWall : public GameObject
{
public:
    static IceWall* createBreakable(Vec2 bottomCenter);
    static IceWall* createClimbable(Vec2 bottomCenter, int segments, int exitDir);
    Rect getWorldRect() const override;
    bool isClimbable() const { return _exitDir != 0; }
    float getTopY() const;
    int getExitDir() const { return _exitDir; }
    bool isBroken() const { return _broken; }
    void breakWall();
    void reset() override;

private:
    static IceWall* createWall(Vec2 bottomCenter, int segments, int exitDir);
    bool initWall(Vec2 bottomCenter, int segments, int exitDir);
    Node* addSegment(float bottomY);

    Node* _visual = nullptr;
    int _segments = 1;
    int _exitDir = 0;
    bool _broken = false;
};

#endif
