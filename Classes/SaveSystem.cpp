#include "SaveSystem.h"
#include "cocos2d.h"

USING_NS_CC;

static const char* KEY_EXISTS = "save_exists";
static const char* KEY_CHECKPOINT = "checkpoint";
static const char* KEY_HAS_AXE = "has_axe";
static const char* KEY_HAS_CRAMPONS = "has_crampons";

bool SaveSystem::hasSave()
{
    return UserDefault::getInstance()->getBoolForKey(KEY_EXISTS, false);
}

SaveData SaveSystem::load()
{
    SaveData data;
    if (!hasSave()) return data;

    auto storage = UserDefault::getInstance();
    data.exists = true;
    data.checkpoint = storage->getIntegerForKey(KEY_CHECKPOINT, 0);
    data.hasAxe = storage->getBoolForKey(KEY_HAS_AXE, false);
    data.hasCrampons = storage->getBoolForKey(KEY_HAS_CRAMPONS, false);
    return data;
}

void SaveSystem::save(const SaveData& data)
{
    auto storage = UserDefault::getInstance();
    storage->setBoolForKey(KEY_EXISTS, true);
    storage->setIntegerForKey(KEY_CHECKPOINT, data.checkpoint);
    storage->setBoolForKey(KEY_HAS_AXE, data.hasAxe);
    storage->setBoolForKey(KEY_HAS_CRAMPONS, data.hasCrampons);
    storage->flush();
}

void SaveSystem::clear()
{
    auto storage = UserDefault::getInstance();
    storage->deleteValueForKey(KEY_EXISTS);
    storage->deleteValueForKey(KEY_CHECKPOINT);
    storage->deleteValueForKey(KEY_HAS_AXE);
    storage->deleteValueForKey(KEY_HAS_CRAMPONS);
    storage->flush();
}
