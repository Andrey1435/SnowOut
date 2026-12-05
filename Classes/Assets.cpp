#include "Assets.h"

std::string Assets::playerFrame(const std::string& set, const std::string& name)
{
    return "sprites/Player/" + set + "/player_" + name + ".png";
}