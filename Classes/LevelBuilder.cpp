#include "LevelBuilder.h"
#include "Zones.h"
#include "Pickup.h"

void LevelBuilder::build(LevelContext& ctx, const SaveData& save)
{
    buildZone1(ctx);
    buildZone2(ctx);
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
}
