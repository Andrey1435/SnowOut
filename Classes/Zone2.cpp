#include "Zones.h"
#include "Assets.h"
#include "Config.h"
#include "Pickup.h"
#include "Platform.h"

void buildZone2(LevelContext& ctx)
{
    const float zoneStartX = 6000.0f;
    const float zoneEndX = 12000.0f;
    const float exitSurfaceY = 2400.0f;
    const float tileWidth = Config::PLATFORM_TILE_W;
    const float tileHeight = Config::PLATFORM_TILE_H;
    const float plankWidth = 160 * Config::PLANK_SCALE;
    const float icicleMountOverlap = 11;

    const Rect zone1Exit = ctx.platforms.back()->getWorldRect();
    const float entryX = zone1Exit.getMaxX();
    const float surfaceY = zone1Exit.getMaxY();
    const float floorY = surfaceY - tileHeight;

    ctx.zoneBounds[1] = Rect(zoneStartX, floorY, zoneEndX - zoneStartX,
                             exitSurfaceY + Config::DESIGN_H - floorY);

    // The checkpoint is on the first bank, before the ravines and hazards.
    const int entryTiles = 4;
    const int firstBridgePlanks = 3;
    const float firstGapX = entryX + entryTiles * tileWidth;
    ctx.addPlatform(Vec2(entryX, floorY), entryTiles, PlatformType::Rock);
    ctx.addCampfire(Vec2(zoneStartX + 100, surfaceY));
    ctx.addBridge(Vec2(firstGapX, surfaceY), firstBridgePlanks);

    const float firstGapWidth = firstBridgePlanks * plankWidth;
    const float recoveryDrop = 144;
    const float recoveryX = firstGapX + (firstGapWidth - tileWidth) / 2;
    const float recoveryY = surfaceY - recoveryDrop;
    ctx.addTunnel(Rect(firstGapX, recoveryY - tileHeight, firstGapWidth, recoveryDrop + tileHeight));
    ctx.addPlatform(Vec2(recoveryX, recoveryY - tileHeight), 1, PlatformType::Ice);

    // The step lets the player go over the tunnel or drop down into it for the gear.
    const int tunnelBankTiles = 5;
    const float tunnelBankX = firstGapX + firstBridgePlanks * plankWidth;
    const float tunnelX = tunnelBankX + 440;
    const float tunnelHeight = 176;
    const int tunnelRoofTiles = 3;
    ctx.addPlatform(Vec2(tunnelBankX, floorY), tunnelBankTiles, PlatformType::Rock);
    ctx.addPlatform(Vec2(tunnelBankX + 128, surfaceY), 1, PlatformType::Rock);
    const float tunnelBackgroundOverlap = 24.0f;
    ctx.addTunnel(Rect(tunnelX, surfaceY, tunnelRoofTiles * tileWidth,
                       tunnelHeight + tunnelBackgroundOverlap));
    ctx.addPlatform(Vec2(tunnelX, surfaceY + tunnelHeight), tunnelRoofTiles, PlatformType::Rock);
    ctx.addPickup(PickupType::Crampons, Vec2(tunnelX + 340, surfaceY + Config::ITEM_TRIGGER_SIZE / 2));
    ctx.addIcicle(Vec2(tunnelX + 590, surfaceY + tunnelHeight + icicleMountOverlap));

    const int secondBridgePlanks = 4;
    const float secondGapX = tunnelBankX + tunnelBankTiles * tileWidth;
    ctx.addBridge(Vec2(secondGapX, surfaceY), secondBridgePlanks);

    const float iceBankX = secondGapX + secondBridgePlanks * plankWidth;
    const float rockBankX = iceBankX + 2 * tileWidth;
    ctx.addPlatform(Vec2(iceBankX, floorY), 2, PlatformType::Ice);
    ctx.addPlatform(Vec2(rockBankX, floorY), 2, PlatformType::Rock);
    const float iceOverhangY = surfaceY + 280;
    ctx.addPlatform(Vec2(iceBankX + 64, iceOverhangY), 1, PlatformType::Rock);
    ctx.addIcicle(Vec2(iceBankX + 190, iceOverhangY + icicleMountOverlap));
    ctx.addSpikes(Vec2(rockBankX + 36, surfaceY), 76);
    ctx.addBreakableWall(Vec2(rockBankX + 325, surfaceY));

    // Each ledge is above jump height. Its edge leaves room to climb beside it.
    const float ledgeRise = (exitSurfaceY - surfaceY) / 4;
    const float ledgeGap = 8;
    const float wallInset = 32;
    const float treeOffset = Config::DECOR_SINK + Config::TREE_BOTTOM_PADDING * Config::TREE_SCALE;
    const float pileOffset = Config::DECOR_SINK + Config::SNOW_PILE_BOTTOM_PADDING * Config::SNOW_PILE_SCALE;

    const float firstBankEndX = rockBankX + 2 * tileWidth;
    const float firstLedgeX = firstBankEndX + ledgeGap;
    const float firstLedgeY = surfaceY + ledgeRise;
    ctx.addClimbWall(Vec2(firstBankEndX - wallInset, surfaceY), 2, 1);
    ctx.addTunnel(Rect(firstBankEndX - 2 * wallInset, surfaceY,
                       2 * tileWidth + ledgeGap + 2 * wallInset, ledgeRise));
    ctx.addPlatform(Vec2(firstLedgeX, firstLedgeY - tileHeight), 2, PlatformType::Rock);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(firstLedgeX + 160, firstLedgeY - pileOffset), Config::SNOW_PILE_SCALE);

    const float secondBankEndX = firstLedgeX + 2 * tileWidth;
    const float secondLedgeX = secondBankEndX + ledgeGap;
    const float secondLedgeY = firstLedgeY + ledgeRise;
    ctx.addClimbWall(Vec2(secondBankEndX - wallInset, firstLedgeY), 2, 1);
    ctx.addTunnel(Rect(secondBankEndX - 2 * wallInset, firstLedgeY,
                       2 * tileWidth + ledgeGap + 2 * wallInset, ledgeRise));
    ctx.addPlatform(Vec2(secondLedgeX, secondLedgeY - tileHeight), 2, PlatformType::Ice);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(secondLedgeX + 160, secondLedgeY - pileOffset), Config::SNOW_PILE_SCALE);

    const float thirdBankEndX = secondLedgeX + 2 * tileWidth;
    const float thirdLedgeX = thirdBankEndX + ledgeGap;
    const float thirdLedgeY = secondLedgeY + ledgeRise;
    ctx.addClimbWall(Vec2(thirdBankEndX - wallInset, secondLedgeY), 2, 1);
    ctx.addTunnel(Rect(thirdBankEndX - 2 * wallInset, secondLedgeY,
                       2 * tileWidth + ledgeGap + 2 * wallInset, ledgeRise));
    ctx.addPlatform(Vec2(thirdLedgeX, thirdLedgeY - tileHeight), 2, PlatformType::Rock);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(thirdLedgeX + 160, thirdLedgeY - pileOffset), Config::SNOW_PILE_SCALE);
    ctx.addDecor(Assets::TREE, Vec2(thirdLedgeX + 310, thirdLedgeY - treeOffset), Config::TREE_SCALE);

    const float finalBankEndX = thirdLedgeX + 2 * tileWidth;
    const float finalLedgeX = finalBankEndX + ledgeGap;
    const float finalLedgeY = thirdLedgeY + ledgeRise;
    ctx.addClimbWall(Vec2(finalBankEndX - wallInset, thirdLedgeY), 2, 1);
    ctx.addTunnel(Rect(finalBankEndX - 2 * wallInset, thirdLedgeY,
                       3 * tileWidth + ledgeGap + 2 * wallInset, ledgeRise));
    ctx.addPlatform(Vec2(finalLedgeX, finalLedgeY - tileHeight), 3, PlatformType::Rock);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(finalLedgeX + 160, finalLedgeY - pileOffset), Config::SNOW_PILE_SCALE);

    ctx.addDecor(Assets::TREE, Vec2(zoneStartX + 320, surfaceY - treeOffset), Config::TREE_SCALE);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(rockBankX + 180, surfaceY - pileOffset), Config::SNOW_PILE_SCALE);

    const float deathY = surfaceY - 450;
    ctx.addDeathZone(Rect(entryX, -Config::DESIGN_H, zoneEndX - entryX,
                          deathY + Config::DESIGN_H));
}
