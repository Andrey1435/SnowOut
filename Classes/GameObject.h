#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "cocos2d.h"

USING_NS_CC;

class GameObject : public Node
{
public:
    virtual void reset() {}
    virtual Rect getWorldRect() const { return getBoundingBox(); }
};

#endif
