#ifndef PICKUP_H
#define PICKUP_H

#include "GameObject.h"

enum class PickupType { Axe, Crampons, Fuel };

class Pickup : public GameObject
{
public:
    static Pickup* create(PickupType type, Vec2 position);
    PickupType getType() const { return _type; }
    bool isCollected() const { return _collected; }
    Rect getWorldRect() const override;
    void collect(bool animate = true);
    void reset() override;

private:
    bool init(PickupType type, Vec2 position);

    PickupType _type = PickupType::Axe;
    Node* _visual = nullptr;
    bool _collected = false;
    float _visualScale = 1.0f;
};

#endif
