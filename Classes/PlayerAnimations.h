#ifndef PLAYER_ANIMATIONS_H
#define PLAYER_ANIMATIONS_H

#include <string>

namespace cocos2d
{
    class Animation;
    class SpriteFrame;
}

class PlayerAnimations
{
public:
    static void preload();
    static cocos2d::Animation* get(const std::string& set, const std::string& name);
    static cocos2d::SpriteFrame* frame(const std::string& set, const std::string& name);
};

#endif
