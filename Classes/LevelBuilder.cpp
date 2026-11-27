#include "LevelBuilder.h"
#include "Zones.h"

void LevelBuilder::build(LevelContext& ctx, const SaveData& save)
{
    buildZone1(ctx);
    buildZone2(ctx);
    buildZone3(ctx);
    buildZone4(ctx);

    ctx.worldBounds = ctx.zoneBounds[0];
    for (const auto& bounds : ctx.zoneBounds)
        ctx.worldBounds.merge(bounds);
}
