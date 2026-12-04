#ifndef VICTORY_SCENE_H
#define VICTORY_SCENE_H

#include "cocos2d.h"

class VictoryScene : public cocos2d::Scene
{
public:
    CREATE_FUNC(VictoryScene);
    void onEnter() override;

private:
    bool init() override;
};

#endif
