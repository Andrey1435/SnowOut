#include "LevelContext.h"
#include "Platform.h"

USING_NS_CC;

Platform* LevelContext::addPlatform(Vec2 leftBottom, int tiles, PlatformType type)
{
    auto platform = Platform::create(leftBottom, tiles, type);
    world->addChild(platform);
    platforms.push_back(platform);
    return platform;
}

IceWall* LevelContext::addBreakableWall(Vec2 bottomCenter)
{
    return nullptr;
}

IceWall* LevelContext::addClimbWall(Vec2 bottomCenter, int segments, int exitDir)
{
    return nullptr;
}

Pickup* LevelContext::addPickup(PickupType type, Vec2 position)
{
    return nullptr;
}

Campfire* LevelContext::addCampfire(Vec2 position)
{
    return nullptr;
}

Icicle* LevelContext::addIcicle(Vec2 top)
{
    return nullptr;
}

Spikes* LevelContext::addSpikes(Vec2 leftBottom, float width)
{
    return nullptr;
}

CollapsingBridge* LevelContext::addBridge(Vec2 leftTop, int planks)
{
    return nullptr;
}

void LevelContext::addDeathZone(Rect area)
{
}

Sprite* LevelContext::addDecor(const char* path, Vec2 position, float scale, int z)
{
    return nullptr;
}

void LevelContext::addTunnel(Rect area)
{
}

void LevelContext::resetAll()
{
}

int LevelContext::zoneAt(Vec2 point)
{
    for (int i = 0; i < (int)zoneBounds.size(); i++)
        if (zoneBounds[i].containsPoint(point)) return i;

    for (int i = (int)zoneBounds.size() - 1; i > 0; i--)
        if (point.x >= zoneBounds[i].getMinX()) return i;

    return 0;
}
