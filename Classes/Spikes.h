#ifndef SPIKES_H
#define SPIKES_H

#include "GameObject.h"

class Spikes : public GameObject
{
public:
    static Spikes* create(Vec2 leftBottom, float width);
    virtual Rect getWorldRect() const override;

private:
    bool init(Vec2 leftBottom, float width);
    void addSprites();

    float _width = 0;
};

#endif
