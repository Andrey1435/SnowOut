#ifndef ROAD_SECTION_H
#define ROAD_SECTION_H

#include "RoadObstacle.h"
#include <functional>
#include <vector>

class Vehicle;
class Pickup;

class RoadSection : public Node
{
public:
    static RoadSection* create(Vec2 left, int tiles);
    void addObstacle(ObstacleType type, int lane, float x);
    void addFuelCan(int lane, float x);
    int update(float dt, Vehicle* car);
    void resetAll();
    Vec2 getStartPos() const { return _start; }
    float getEndX() const { return _endX; }
    float getLaneY(int lane) const { return _laneY[lane]; }
    float getFarEdgeY() const;

    std::function<void()> onCrash;

private:
    bool init(Vec2 left, int tiles);
    bool hitsObstacle(const Rect& before, const Rect& after, const RoadObstacle& obstacle) const;
    Vec2 _start;
    float _endX = 0.0f;
    float _laneY[2] = {};
    std::vector<RoadObstacle*> _obstacles;
    std::vector<Pickup*> _fuelCans;
};

#endif
