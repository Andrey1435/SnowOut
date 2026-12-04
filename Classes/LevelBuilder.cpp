#include "LevelBuilder.h"
#include "Zones.h"
#include "Pickup.h"
#include "Config.h"

void LevelBuilder::build(LevelContext& ctx, const SaveData& save)
{
    buildZone1(ctx);
    buildZone2(ctx);
    // Use checkpoint 1 in zone 1 until zone 2 supplies its own campfire.
    if (!ctx.getCheckpoint(1))
        ctx.addCampfire(ctx.zoneBounds[0].origin + Vec2(Config::TEST_CAMPFIRE_X, Config::PLATFORM_TILE_H), 1);
    buildZone3(ctx);
    buildZone4(ctx);

    if (save.exists)
    {
        for (auto pickup : ctx.pickups)
        {
            const auto type = pickup->getType();
            if ((type == PickupType::Axe && save.hasAxe) ||
                (type == PickupType::Crampons && save.hasCrampons))
                pickup->collect(false);
        }
    }

    ctx.worldBounds = ctx.zoneBounds[0];
    for (const auto& bounds : ctx.zoneBounds)
        ctx.worldBounds.merge(bounds);
    ctx.addDeathZone(Rect(ctx.worldBounds.getMinX() - Config::DESIGN_W, -Config::DESIGN_H,
                          ctx.worldBounds.size.width + 2 * Config::DESIGN_W, Config::DESIGN_H));
}
