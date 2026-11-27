#ifndef LEVEL_BUILDER_H
#define LEVEL_BUILDER_H

#include "LevelContext.h"
#include "SaveSystem.h"

class LevelBuilder
{
public:
    static void build(LevelContext& ctx, const SaveData& save);
};

#endif
