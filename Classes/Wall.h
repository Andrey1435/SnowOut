#ifndef WALL_H
#define WALL_H

#include "GameObject.h"

class Wall : public GameObject
{
public:
    static Wall* create(Vec2 leftBottom, Size size, const char* texture, float spriteOffsetX);

private:
    bool init(Vec2 leftBottom, Size size, const char* texture, float spriteOffsetX);
    void addSprite(Size size, const char* texture, float spriteOffsetX);
    void addBody(Size size);
};

#endif
