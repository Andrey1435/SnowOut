#ifndef CAR_H
#define CAR_H
#include "cocos2d.h"

enum class CarState { Parked, Cutscene, Driving, Crashed, Stopped };

class Car : public cocos2d::Node
{
public:
    CREATE_FUNC(Car);
    void placeAt(cocos2d::Vec2 position, int lane);
    void startDriving(float speed, CarState state = CarState::Driving);
    void stop();
    void update(float dt) override;
    bool switchLane(int dir, float laneY0, float laneY1);
    void crash();
    cocos2d::Rect getHitRect() const;
    int getLane() const;
    CarState getState() const { return _state; }
private:
    bool init() override;
    void addBody();
    cocos2d::Node* addWheel(float x);
    void addHeadlight();
    cocos2d::Node* _wheels[2] = {};
    CarState _state = CarState::Parked;
    float _speed = 0.0f;
    int _lane = 0;
    int _targetLane = 0;
    float _laneStartY = 0.0f;
    float _laneTargetY = 0.0f;
    float _laneTime = 0.0f;
};

#endif