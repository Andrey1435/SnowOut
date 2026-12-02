#include "Zones.h"
#include "Assets.h"
#include "Config.h"
#include "Platform.h"

void buildZone1(LevelContext& ctx)
{
    ctx.zoneBounds[0] = Rect(0, 0, 6000, 2160);

    const float floorTop = Config::PLATFORM_TILE_H;

    ctx.addPlatform(Vec2(0, 0), 6, PlatformType::Rock);
    ctx.addPlatform(Vec2(1728, 0), 1, PlatformType::Rock);
    ctx.addPlatform(Vec2(1984, 0), 3, PlatformType::Ice);
    ctx.addPlatform(Vec2(2752, 0), 13, PlatformType::Rock);

    ctx.addPlatform(Vec2(900, floorTop), 1, PlatformType::Rock);
    ctx.addPlatform(Vec2(1156, floorTop), 1, PlatformType::Rock);
    ctx.addPlatform(Vec2(1156, floorTop + 64), 1, PlatformType::Rock);

    ctx.addPlatform(Vec2(2816, floorTop), 1, PlatformType::Rock);

    ctx.addTunnel(Rect(3136, floorTop, 768, 160));
    ctx.addPlatform(Vec2(3136, 224), 4, PlatformType::Rock);
    ctx.addPlatform(Vec2(3904, floorTop), 1, PlatformType::Tunnel);
    ctx.addPlatform(Vec2(3904, floorTop + 64), 1, PlatformType::Tunnel);
    ctx.addPlatform(Vec2(3904, floorTop + 128), 1, PlatformType::Tunnel);

    ctx.addPlatform(Vec2(4224, 404), 2, PlatformType::Rock);
    ctx.addPlatform(Vec2(4800, 584), 2, PlatformType::Rock);
    ctx.addPlatform(Vec2(5376, 764), 3, PlatformType::Rock);

    const float decorTop = floorTop - Config::DECOR_SINK;
    const float tentY = decorTop - Config::TENT_BOTTOM_PADDING * Config::TENT_SCALE;
    const float treeY = decorTop - Config::TREE_BOTTOM_PADDING * Config::TREE_SCALE;
    const float pileY = decorTop - Config::SNOW_PILE_BOTTOM_PADDING * Config::SNOW_PILE_SCALE;

    ctx.addDecor(Assets::TENT_WRECK, Vec2(120, tentY), Config::TENT_SCALE);
    ctx.addDecor(Assets::TREE, Vec2(640, treeY), Config::TREE_SCALE);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(520, pileY), Config::SNOW_PILE_SCALE);
    ctx.addDecor(Assets::TREE, Vec2(1850, treeY), Config::TREE_SCALE);
    ctx.addDecor(Assets::TREE, Vec2(4500, treeY), Config::TREE_SCALE);
    ctx.addDecor(Assets::SNOW_PILE, Vec2(5000, pileY), Config::SNOW_PILE_SCALE);

    ctx.addCampfire(Vec2(Config::FIRST_CAMPFIRE_X, floorTop));
    ctx.addDeathZone(Rect(-Config::DESIGN_W, -Config::DESIGN_H,
                          ctx.zoneBounds[0].size.width + 2 * Config::DESIGN_W, Config::DESIGN_H));
}
