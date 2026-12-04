#ifndef ROAD_OBSTACLE_H
#define ROAD_OBSTACLE_H

#include "GameObject.h"

enum class ObstacleType { IceWall, Tree };

class RoadObstacle : public GameObject
{
public:
    static RoadObstacle* create(ObstacleType type, int lane, Vec2 position);
    Rect getHitRect() const;
    int getLane() const { return _lane; }
    bool isDestroyed() const { return _destroyed; }
    bool isIceWall() const { return _type == ObstacleType::IceWall; }
    void shatter();
    void reset() override;

private:
    bool init(ObstacleType type, int lane, Vec2 position);
    ObstacleType _type = ObstacleType::Tree;
    int _lane = 0;
    bool _destroyed = false;
    Node* _visual = nullptr;
};

#endif
