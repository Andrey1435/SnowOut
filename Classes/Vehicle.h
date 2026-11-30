#ifndef VEHICLE_H
#define VEHICLE_H

#include "cocos2d.h"

enum class VehicleState { Parked, Driving, Stopped };

class Vehicle : public cocos2d::Node
{
public:
    CREATE_FUNC(Vehicle);
    void placeAt(cocos2d::Vec2 position, int lane);
    void startDriving(float speed);
    void stop();
    void update(float dt) override;
    int getLane() const;

private:
    bool init() override;
    void addBody();
    cocos2d::Node* addWheel(float x);
    void addHeadlight();

    cocos2d::Node* _wheels[2] = {};
    VehicleState _state = VehicleState::Parked;
    float _speed = 0.0f;
    int _lane = 0;
};

#endif
