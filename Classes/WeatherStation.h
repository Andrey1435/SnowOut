#ifndef WEATHER_STATION_H
#define WEATHER_STATION_H

#include "GameObject.h"

class Vehicle;

class WeatherStation : public GameObject
{
public:
    static WeatherStation* create(Vec2 position);
    bool finish(Vehicle* car);
    void reset() override;

private:
    bool init(Vec2 position);
    float _stopX = 0.0f;
    Vec2 _playerExitPos;
    Node* _survivor = nullptr;
};

#endif
