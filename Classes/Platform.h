#ifndef PLATFORM_H
#define PLATFORM_H

#include "GameObject.h"

enum class PlatformType { Rock, Ice };

class Platform : public GameObject
{
public:
    static Platform* create(Vec2 leftBottom, int tiles, PlatformType type, bool solid = true);

    PlatformType getType() const { return _type; }
    int getTiles() const { return _tiles; }

private:
    bool init(Vec2 leftBottom, int tiles, PlatformType type, bool solid);
    void addSprites();
    void addBody();

    PlatformType _type = PlatformType::Rock;
    int _tiles = 0;
};

#endif
