#ifndef ASSETS_H
#define ASSETS_H

#include <string>

using namespace std;

namespace Assets
{
    constexpr const char* FONT = "fonts/arial.ttf";

    constexpr const char* PLAYER_SET_BASE = "base";
    constexpr const char* PLAYER_SET_AXE = "axe";
    constexpr const char* PLAYER_SET_CRAMPONS = "crampons";
    constexpr const char* PLAYER_SET_FULL = "full";

    inline string playerFrame(const string& set, const string& name)
    {
        return "res/Player/" + set + "/player_" + name + ".png";
    }

    constexpr const char* PLATFORM_ROCK = "res/Environment/platform_rock.png";
    constexpr const char* PLATFORM_ICE = "res/Environment/platform_ice.png";
    constexpr const char* ICE_WALL = "res/Environment/ice_wall.png";
    constexpr const char* TREE = "res/Environment/tree.png";
    constexpr const char* SNOW_PILE = "res/Environment/snow_pile.png";
    constexpr const char* SPIKES = "res/Environment/spikes.png";
    constexpr const char* CLIFF_WALL = "res/Environment/cliff_wall.png";
    constexpr const char* TUNNEL_WALL_LEFT = "res/Environment/tunnel_wall_left.png";
    constexpr const char* TUNNEL_WALL_RIGHT = "res/Environment/tunnel_wall_right.png";

    constexpr const char* ITEM_AXE = "res/Items/item_axe.png";
    constexpr const char* ITEM_CRAMPONS = "res/Items/item_crampons.png";
    constexpr const char* ITEM_FUEL = "res/Items/item_fuel.png";

    constexpr const char* BG_SKY[] =
    {
        "res/Scene_1/bg_z1_sky.png",
        "res/Scene_2/bg_z2_sky.png",
        "res/Scene_3/bg_z3_sky.png",
        "res/Scene_4/bg_z4_sky.png"
    };
    constexpr const char* BG_MOUNTAINS[] =
    {
        "res/Scene_1/bg_z1_mountains.png",
        "res/Scene_2/bg_z2_mountains.png",
        "res/Scene_3/bg_z3_mountains.png",
        "res/Scene_4/bg_z4_mountains.png"
    };

    constexpr const char* CAMPFIRE = "res/Environment/campfire.png";
    constexpr const char* TENT_WRECK = "res/Scene_1/tent_wreck.png";
    constexpr const char* BRIDGE_PLANK = "res/Scene_2/bridge_plank.png";
    constexpr const char* ICICLE = "res/Scene_2/icicle.png";
    constexpr const char* HANGAR_BUILDING = "res/Scene_3/hangar_building.png";
    constexpr const char* HANGAR_GATE = "res/Scene_3/hangar_gate.png";
    constexpr const char* WEATHER_STATION = "res/Scene_4/weather_station.png";

    constexpr const char* CAR_BODY = "res/Car/car_body.png";
    constexpr const char* CAR_WHEEL = "res/Car/car_wheel.png";
    constexpr const char* CAR_HEADLIGHT = "res/Car/car_headlight.png";

    constexpr const char* UI_BAR_BG = "res/UI/ui_bar_bg.png";
    constexpr const char* UI_BAR_FILL = "res/UI/ui_bar_fill.png";
    constexpr const char* UI_BUTTON_PAUSE = "res/UI/ui_button_pause.png";
    constexpr const char* UI_BUTTON_RESUME = "res/UI/ui_button_resume.png";
    constexpr const char* UI_BUTTON_RESTART = "res/UI/ui_button_restart.png";
    constexpr const char* UI_WARMTH = "res/UI/ui_warmth.png";
    constexpr const char* UI_FUEL = "res/UI/ui_fuel.png";
    constexpr const char* UI_HEALTH = "res/UI/ui_health.png";
    constexpr const char* UI_ENERGY = "res/UI/ui_energy.png";

    constexpr const char* MUSIC_MENU = "res/Audio/music_menu.mp3";
    constexpr const char* MUSIC_GAME = "res/Audio/music_game.mp3";
    constexpr const char* MUSIC_DRIVE = "res/Audio/music_drive.mp3";

    constexpr const char* SFX_JUMP = "res/Audio/sfx_jump.mp3";
    constexpr const char* SFX_LAND = "res/Audio/sfx_land.mp3";
    constexpr const char* SFX_HURT = "res/Audio/sfx_hurt.mp3";
    constexpr const char* SFX_DEATH = "res/Audio/sfx_death.mp3";
    constexpr const char* SFX_PICKUP = "res/Audio/sfx_pickup.mp3";
    constexpr const char* SFX_ICE_BREAK = "res/Audio/sfx_ice_break.mp3";
    constexpr const char* SFX_ICICLE_CRACK = "res/Audio/sfx_icicle_crack.mp3";
    constexpr const char* SFX_BRIDGE = "res/Audio/sfx_bridge.mp3";
    constexpr const char* SFX_CHECKPOINT = "res/Audio/sfx_checkpoint.mp3";
    constexpr const char* SFX_GATE = "res/Audio/sfx_gate.mp3";
    constexpr const char* SFX_CAR_ENGINE = "res/Audio/sfx_car_engine.mp3";
    constexpr const char* SFX_LANE = "res/Audio/sfx_lane.mp3";
    constexpr const char* SFX_CAR_CRASH = "res/Audio/sfx_car_crash.mp3";
    constexpr const char* SFX_WIN = "res/Audio/sfx_win.mp3";
    constexpr const char* SFX_BUTTON = "res/Audio/sfx_button.mp3";

    constexpr const char* FX_SNOWFLAKE = "res/FX/snowflake.png";
    constexpr const char* FX_ICE_SHARD = "res/FX/ice_shard.png";
    constexpr const char* UI_BUTTON_MENU = "res/UI/ui_button_menu.png";
    constexpr const char* UI_BUTTON_CONFIRM = "res/UI/ui_button_confirm.png";
    constexpr const char* UI_BUTTON_CANCEL = "res/UI/ui_button_cancel.png";
    constexpr const char* UI_BUTTON_RESUME_SELECTED = "res/UI/ui_button_resume_selected.png";
    constexpr const char* UI_BUTTON_RESTART_SELECTED = "res/UI/ui_button_restart_selected.png";
    constexpr const char* UI_BUTTON_PAUSE_SELECTED = "res/UI/ui_button_pause_selected.png";
    constexpr const char* UI_BUTTON_MENU_SELECTED = "res/UI/ui_button_menu_selected.png";
    constexpr const char* UI_BUTTON_CONFIRM_SELECTED = "res/UI/ui_button_confirm_selected.png";
    constexpr const char* UI_BUTTON_CANCEL_SELECTED = "res/UI/ui_button_cancel_selected.png";
    constexpr const char* MUSIC_VICTORY = "res/Audio/music_victory.mp3";
}

#endif
