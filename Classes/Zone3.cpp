#include "Zones.h"
#include "Assets.h"
#include "Config.h"
#include "Hangar.h"
#include "Pickup.h"
#include "Platform.h"

void buildZone3(LevelContext& ctx)
{
    const float zoneStartX = 12000.0f;
    const float roadX = Config::ROAD_WORLD_X;
    const float hangarSurfaceY = Config::ROAD_WORLD_Y + Config::DRIVING_FLOOR_Y;
    const float tileWidth = Config::PLATFORM_TILE_W;
    const float tileHeight = Config::PLATFORM_TILE_H;

    const Rect zone2Exit = ctx.platforms.back()->getWorldRect();
    const float entryX = zone2Exit.getMaxX();
    const float entryY = zone2Exit.getMaxY();
    ctx.zoneBounds[2] = Rect(zoneStartX, entryY, roadX - zoneStartX, 2400);

    const int entryTiles = 3;
    ctx.addPlatform(Vec2(entryX, entryY - tileHeight), entryTiles, PlatformType::Rock);
    ctx.addCampfire(Vec2(entryX + 140, entryY));

    const float firstJumpX = entryX + entryTiles * tileWidth + 72;
    const float firstJumpY = entryY + 144;
    const int firstJumpTiles = 2;
    ctx.addPlatform(Vec2(firstJumpX, firstJumpY - tileHeight), firstJumpTiles, PlatformType::Ice);

    const float ledgeGap = 8;
    const float wallInset = 24;
    const float climbRise = 420;
    const int climbLedgeTiles = 3;
    const float firstBankEndX = firstJumpX + firstJumpTiles * tileWidth;
    const float firstClimbX = firstBankEndX + ledgeGap;
    const float firstClimbY = firstJumpY + climbRise;
    ctx.addClimbWall(Vec2(firstBankEndX - wallInset, firstJumpY), 2, 1);
    ctx.addTunnel(Rect(firstBankEndX - 2 * wallInset, firstJumpY,
                       climbLedgeTiles * tileWidth + ledgeGap + 2 * wallInset, climbRise));
    ctx.addPlatform(Vec2(firstClimbX, firstClimbY - tileHeight), climbLedgeTiles, PlatformType::Rock);

    const float secondJumpX = firstClimbX + climbLedgeTiles * tileWidth + 64;
    const float secondJumpY = firstClimbY + 128;
    const int secondJumpTiles = 2;
    ctx.addPlatform(Vec2(secondJumpX, secondJumpY - tileHeight), secondJumpTiles, PlatformType::Ice);

    const float secondBankEndX = secondJumpX + secondJumpTiles * tileWidth;
    const float secondClimbX = secondBankEndX + ledgeGap;
    const float secondClimbY = secondJumpY + climbRise;
    ctx.addClimbWall(Vec2(secondBankEndX - wallInset, secondJumpY), 2, 1);
    ctx.addTunnel(Rect(secondBankEndX - 2 * wallInset, secondJumpY,
                       climbLedgeTiles * tileWidth + ledgeGap + 2 * wallInset, climbRise));
    ctx.addPlatform(Vec2(secondClimbX, secondClimbY - tileHeight), climbLedgeTiles, PlatformType::Rock);

    const float summitX = secondClimbX + climbLedgeTiles * tileWidth + 72;
    const float hangarApproachX = roadX - Config::HANGAR_APPROACH_TILES * tileWidth;
    ctx.addPlatform(Vec2(summitX, hangarSurfaceY - tileHeight), 3, PlatformType::Rock);

    const float treeOffset = Config::DECOR_SINK + Config::TREE_BOTTOM_PADDING * Config::TREE_SCALE;
    ctx.addDecor(Assets::TREE, Vec2(entryX + 440, entryY - treeOffset), Config::TREE_SCALE);
    ctx.addDecor(Assets::TREE, Vec2(firstClimbX + 370, firstClimbY - treeOffset), Config::TREE_SCALE);
    const float pileOffset = Config::DECOR_SINK + Config::SNOW_PILE_BOTTOM_PADDING * Config::SNOW_PILE_SCALE;
    ctx.addDecor(Assets::SNOW_PILE, Vec2(secondClimbX + 420, secondClimbY - pileOffset), Config::SNOW_PILE_SCALE);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(summitX + 480, hangarSurfaceY - pileOffset), Config::SNOW_PILE_SCALE);

    const float deathY = entryY - 460;
    ctx.addDeathZone(Rect(entryX, 0, roadX - entryX, deathY));

    ctx.addPlatform(Vec2(hangarApproachX, hangarSurfaceY - tileHeight),
                    Config::HANGAR_APPROACH_TILES, PlatformType::Rock);
    const Vec2 carPark(roadX + Config::HANGAR_CAR_X, hangarSurfaceY);
    ctx.hangar = Hangar::create(carPark, roadX + Config::HANGAR_GATE_X);
    ctx.world->addChild(ctx.hangar, -1);
    ctx.addPickup(PickupType::Fuel, carPark + Vec2(Config::HANGAR_FUEL_OFFSET_X, Config::ITEM_TRIGGER_SIZE / 2));
}
