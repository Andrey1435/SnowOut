#ifndef PLAYER_H
#define PLAYER_H

#include "cocos2d.h"

class Player : public cocos2d::Node
{
public:
    CREATE_FUNC(Player);

private:
    bool init() override;
};

#endif
