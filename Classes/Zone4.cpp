#include "Zones.h"
#include "Config.h"
#include "Platform.h"

void buildZone4(LevelContext& ctx)
{
    ctx.zoneBounds[3] = Rect(18000, 3600, 6000, 2160);
    const auto origin = ctx.zoneBounds[3].origin;
    ctx.roadStart = origin + Vec2(Config::DRIVING_START_X, Config::DRIVING_FLOOR_Y);
    ctx.roadEndX = origin.x + Config::PLATFORM_TILE_W * Config::DRIVING_PREVIEW_TILE_COUNT - Config::CAR_BODY_W / 2;
    ctx.addPlatform(origin + Vec2(0, Config::DRIVING_FLOOR_Y - Config::PLATFORM_TILE_H),
                    Config::DRIVING_PREVIEW_TILE_COUNT, PlatformType::Rock);
}
