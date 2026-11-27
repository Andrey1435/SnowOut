#include "Zones.h"
#include "Platform.h"

void buildZone1(LevelContext& ctx)
{
    ctx.zoneBounds[0] = Rect(0, 0, 6000, 2160);

    ctx.addPlatform(Vec2(0, 0), 8, PlatformType::Rock);
    ctx.addPlatform(Vec2(2048, 0), 4, PlatformType::Ice);
    ctx.addPlatform(Vec2(3072, 0), 11, PlatformType::Rock);

    ctx.addPlatform(Vec2(400, 180), 2, PlatformType::Rock);
    ctx.addPlatform(Vec2(1000, 360), 2, PlatformType::Ice);
    ctx.addPlatform(Vec2(1600, 540), 1, PlatformType::Rock);
}
