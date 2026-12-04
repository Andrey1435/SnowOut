#ifndef VEHICLE_H
#define VEHICLE_H

#include "cocos2d.h"

enum class VehicleState { Parked, Cutscene, Driving, Crashed, Stopped };

class Vehicle : public cocos2d::Node
{
public:
    CREATE_FUNC(Vehicle);
    void placeAt(cocos2d::Vec2 position, int lane);
    void startDriving(float speed, VehicleState state = VehicleState::Driving);
    void stop();
    void update(float dt) override;
    bool switchLane(int dir, float laneY0, float laneY1);
    void crash();
    cocos2d::Rect getHitRect() const;
    int getLane() const;
    VehicleState getState() const { return _state; }

private:
    bool init() override;
    void addBody();
    cocos2d::Node* addWheel(float x);
    void addHeadlight();

    cocos2d::Node* _wheels[2] = {};
    VehicleState _state = VehicleState::Parked;
    float _speed = 0.0f;
    int _lane = 0;
    int _targetLane = 0;
    float _laneStartY = 0.0f;
    float _laneTargetY = 0.0f;
    float _laneTime = 0.0f;
};

#endif
