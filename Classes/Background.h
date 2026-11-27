#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "cocos2d.h"

USING_NS_CC;

class Background : public Node
{
public:
    virtual bool init() override;
    void setZone(int zone, bool instant);
    void updateView(Vec2 viewOrigin);

    CREATE_FUNC(Background);

private:
    Sprite* addSprite(const char* path);
    void setupLayer(int layer, int zone, int zOrder);
    void hideLayer(int layer);

    Sprite* _sky[2] = {};
    Sprite* _mountains[2][2] = {};
    int _zone = -1;
    int _front = 0;
};

#endif
