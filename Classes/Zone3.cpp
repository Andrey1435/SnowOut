#include "Zones.h"
#include "Config.h"
#include "Hangar.h"
#include "Pickup.h"
#include "Platform.h"

void buildZone3(LevelContext& ctx)
{
    ctx.zoneBounds[2] = Rect(12000, 2400, 6000, 2400);

    const float roadX = Config::ROAD_WORLD_X;
    const float floorY = Config::ROAD_WORLD_Y + Config::DRIVING_FLOOR_Y;
    ctx.addPlatform(Vec2(roadX - Config::HANGAR_APPROACH_TILES * Config::PLATFORM_TILE_W,
                         floorY - Config::PLATFORM_TILE_H),
                    Config::HANGAR_APPROACH_TILES, PlatformType::Rock);
    const Vec2 carPark(roadX + Config::HANGAR_CAR_X, floorY);
    ctx.hangar = Hangar::create(carPark, roadX + Config::HANGAR_GATE_X);
    ctx.world->addChild(ctx.hangar, -1);
    ctx.addPickup(PickupType::Fuel, carPark + Vec2(Config::HANGAR_FUEL_OFFSET_X, Config::ITEM_TRIGGER_SIZE / 2));
}
