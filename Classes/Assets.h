#ifndef ASSETS_H
#define ASSETS_H
#include <string>

namespace Assets
{
    constexpr const char* FONT = "fonts/arial.ttf";
    constexpr const char* PLAYER_SET_BASE = "base";
    constexpr const char* PLAYER_SET_AXE = "axe";
    constexpr const char* PLAYER_SET_CRAMPONS = "crampons";
    constexpr const char* PLAYER_SET_FULL = "full";
    std::string playerFrame(const std::string& set, const std::string& name);
    constexpr const char* PLATFORM_ROCK = "sprites/Environment/platform_rock.png";
    constexpr const char* PLATFORM_ICE = "sprites/Environment/platform_ice.png";
    constexpr const char* ICE_WALL = "sprites/Environment/ice_wall.png";
    constexpr const char* TREE = "sprites/Environment/tree.png";
    constexpr const char* SNOW_PILE = "sprites/Environment/snow_pile.png";
    constexpr const char* SPIKES = "sprites/Environment/spikes.png";
    constexpr const char* CLIFF_WALL = "sprites/Environment/cliff_wall.png";
    constexpr const char* TUNNEL_WALL_LEFT = "sprites/Environment/tunnel_wall_left.png";
    constexpr const char* TUNNEL_WALL_RIGHT = "sprites/Environment/tunnel_wall_right.png";
    constexpr const char* ITEM_AXE = "sprites/Items/item_axe.png";
    constexpr const char* ITEM_CRAMPONS = "sprites/Items/item_crampons.png";
    constexpr const char* ITEM_FUEL = "sprites/Items/item_fuel.png";
    constexpr const char* BG_SKY[] =
    {
        "sprites/Scene_1/bg_z1_sky.png",
        "sprites/Scene_2/bg_z2_sky.png",
        "sprites/Scene_3/bg_z3_sky.png",
        "sprites/Scene_4/bg_z4_sky.png"
    };
    constexpr const char* BG_MOUNTAINS[] =
    {
        "sprites/Scene_1/bg_z1_mountains.png",
        "sprites/Scene_2/bg_z2_mountains.png",
        "sprites/Scene_3/bg_z3_mountains.png",
        "sprites/Scene_4/bg_z4_mountains.png"
    };
    constexpr const char* CAMPFIRE = "sprites/Environment/campfire.png";
    constexpr const char* TENT_WRECK = "sprites/Scene_1/tent_wreck.png";
    constexpr const char* BRIDGE_PLANK = "sprites/Scene_2/bridge_plank.png";
    constexpr const char* ICICLE = "sprites/Scene_2/icicle.png";
    constexpr const char* HANGAR_BUILDING = "sprites/Scene_3/hangar_building.png";
    constexpr const char* HANGAR_GATE = "sprites/Scene_3/hangar_gate.png";
    constexpr const char* WEATHER_STATION = "sprites/Scene_4/weather_station.png";
    constexpr const char* CAR_BODY = "sprites/Car/car_body.png";
    constexpr const char* CAR_WHEEL = "sprites/Car/car_wheel.png";
    constexpr const char* CAR_HEADLIGHT = "sprites/Car/car_headlight.png";
    constexpr const char* UI_BAR_BG = "sprites/UI/ui_bar_bg.png";
    constexpr const char* UI_BAR_FILL = "sprites/UI/ui_bar_fill.png";
    constexpr const char* UI_BUTTON_PAUSE = "sprites/UI/ui_button_pause.png";
    constexpr const char* UI_BUTTON_RESUME = "sprites/UI/ui_button_resume.png";
    constexpr const char* UI_BUTTON_RESTART = "sprites/UI/ui_button_restart.png";
    constexpr const char* UI_FUEL = "sprites/UI/ui_fuel.png";
    constexpr const char* UI_HEALTH = "sprites/UI/ui_health.png";
    constexpr const char* UI_ENERGY = "sprites/UI/ui_energy.png";
    constexpr const char* MUSIC_MENU = "audio/music_menu.mp3";
    constexpr const char* MUSIC_GAME = "audio/music_game.mp3";
    constexpr const char* MUSIC_DRIVE = "audio/music_drive.mp3";
    constexpr const char* SFX_JUMP = "audio/sfx_jump.mp3";
    constexpr const char* SFX_LAND = "audio/sfx_land.mp3";
    constexpr const char* SFX_HURT = "audio/sfx_hurt.mp3";
    constexpr const char* SFX_DEATH = "audio/sfx_death.mp3";
    constexpr const char* SFX_PICKUP = "audio/sfx_pickup.mp3";
    constexpr const char* SFX_ICE_BREAK = "audio/sfx_ice_break.mp3";
    constexpr const char* SFX_ICICLE_CRACK = "audio/sfx_icicle_crack.mp3";
    constexpr const char* SFX_BRIDGE = "audio/sfx_bridge.mp3";
    constexpr const char* SFX_CHECKPOINT = "audio/sfx_checkpoint.mp3";
    constexpr const char* SFX_GATE = "audio/sfx_gate.mp3";
    constexpr const char* SFX_CAR_ENGINE = "audio/sfx_car_engine.mp3";
    constexpr const char* SFX_LANE = "audio/sfx_lane.mp3";
    constexpr const char* SFX_CAR_CRASH = "audio/sfx_car_crash.mp3";
    constexpr const char* SFX_WIN = "audio/sfx_win.mp3";
    constexpr const char* SFX_BUTTON = "audio/sfx_button.mp3";
    constexpr const char* SFX_FOOTSTEP = "audio/sfx_footstep.mp3";
    constexpr const char* FX_SNOWFLAKE = "sprites/FX/snowflake.png";
    constexpr const char* UI_BUTTON_MENU = "sprites/UI/ui_button_menu.png";
    constexpr const char* UI_BUTTON_CONFIRM = "sprites/UI/ui_button_confirm.png";
    constexpr const char* UI_BUTTON_CANCEL = "sprites/UI/ui_button_cancel.png";
    constexpr const char* UI_BUTTON_RESUME_SELECTED = "sprites/UI/ui_button_resume_selected.png";
    constexpr const char* UI_BUTTON_RESTART_SELECTED = "sprites/UI/ui_button_restart_selected.png";
    constexpr const char* UI_BUTTON_PAUSE_SELECTED = "sprites/UI/ui_button_pause_selected.png";
    constexpr const char* UI_BUTTON_MENU_SELECTED = "sprites/UI/ui_button_menu_selected.png";
    constexpr const char* UI_BUTTON_CONFIRM_SELECTED = "sprites/UI/ui_button_confirm_selected.png";
    constexpr const char* UI_BUTTON_CANCEL_SELECTED = "sprites/UI/ui_button_cancel_selected.png";
}

#endif