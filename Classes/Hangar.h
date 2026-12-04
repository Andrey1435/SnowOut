#ifndef HANGAR_H
#define HANGAR_H

#include "GameObject.h"

class Hangar : public GameObject
{
public:
    static Hangar* create(Vec2 carParkPos, float gateX);
    Vec2 getCarParkPos() const { return getPosition(); }
    bool canEnter(const Rect& player) const;
    void updateGate(const Rect& vehicle);
    void smashGate();
    void reset() override;

private:
    bool init(Vec2 carParkPos, float gateX);
    Node* _gate = nullptr;
    Vec2 _gateStart;
    bool _gateBroken = false;
};

#endif
