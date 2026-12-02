#ifndef CAMPFIRE_H
#define CAMPFIRE_H

#include "GameObject.h"

class Campfire : public GameObject
{
public:
    static Campfire* create(Vec2 position, int index);
    int getIndex() const { return _index; }
    Vec2 getSpawnPoint() const { return getPosition(); }
    Rect getWorldRect() const override;
    bool isActivated() const { return _activated; }
    void activate();

private:
    bool init(Vec2 position, int index);

    int _index = 0;
    bool _activated = false;
    Node* _visual = nullptr;
};

#endif
