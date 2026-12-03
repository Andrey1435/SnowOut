#ifndef CONFIG_H
#define CONFIG_H

enum PhysicsCategory : int
{
    CAT_PLAYER = 1,
    CAT_GROUND = 2,
    CAT_ICE = 4,
    CAT_WALL = 8
};

namespace Config
{
    constexpr float DESIGN_W = 1920;
    constexpr float DESIGN_H = 1080;
    constexpr float GRAVITY = -2200;

    constexpr float PLAYER_SCALE = 0.45;
    constexpr float PLAYER_SPRITE_BOTTOM_PADDING = 22.0f;
    constexpr float PLAYER_BODY_W = 60;
    constexpr float PLAYER_BODY_H = 130;
    constexpr float PLAYER_START_X = 200;
    constexpr float PLAYER_START_Y = 120;
    constexpr float PLAYER_WALK_FRAME_TIME = 0.09f;
    constexpr float PLAYER_RUN_FRAME_TIME = 0.06f;

    constexpr float WALK_SPEED = 300;
    constexpr float RUN_SPEED = 430;
    constexpr float JUMP_SPEED = 950;
    constexpr float JUMP_START_TIME = 0.04f;
    constexpr float LAND_TIME = 0.04f;
    constexpr float GROUND_PROBE_START = 2.0f;
    constexpr float GROUND_PROBE_DEPTH = 8.0f;
    constexpr float GROUNDED_VERTICAL_SPEED = 1.0f;
    constexpr float GROUND_ACCEL = 6000;
    constexpr float ICE_ACCEL = 500;
    constexpr float ICE_DECEL = 250;

    constexpr float CLIMB_SPEED = 220;
    constexpr float CLIMB_TOP_PUSH_Y = 600;
    constexpr float CLIMB_TOP_PUSH_X = 250;
    constexpr float CLIMB_TOP_MARGIN = 20.0f;
    constexpr float CLIMB_SWAY_ANGLE = 3.0f;
    constexpr float CLIMB_SWAY_PER_PX = 0.04f;

    constexpr float HEALTH_MAX = 100;
    constexpr float SAFE_FALL_HEIGHT = 400;
    constexpr float FALL_DAMAGE_PER_PX = 0.15;

    constexpr float ENERGY_MAX = 100;
    constexpr float ENERGY_DRAIN = 30;
    constexpr float ENERGY_REGEN = 20;
    constexpr float ENERGY_REGEN_DELAY = 0.6;
    constexpr float ENERGY_MIN_TO_RUN = 15;

    constexpr float INTERACT_DISTANCE = 160;
    constexpr float RESPAWN_DELAY = 0.8;

    constexpr float ICICLE_WARN_TIME = 0.3;
    constexpr float ICICLE_GRAVITY = 2500;
    constexpr float ICICLE_TRIGGER_HALF_W = 120;
    constexpr float ICICLE_WIDTH = 38;
    constexpr float ICICLE_HEIGHT = 96;
    constexpr float ICICLE_HIT_WIDTH_RATIO = 0.6;
    constexpr float ICICLE_SHAKE_X = 3;
    constexpr float ICICLE_SHAKE_SPEED = 60;
    constexpr float ICICLE_SHATTER_TIME = 0.15;

    constexpr float BRIDGE_COLLAPSE_DELAY = 0.4;
    constexpr float BRIDGE_PLANK_INTERVAL = 0.2;
    constexpr float BRIDGE_FALL_TIME = 0.7;
    constexpr float BRIDGE_FALL_DISTANCE = 800;
    constexpr float BRIDGE_FALL_ROTATION = 60;
    constexpr float FEET_RECT_HALF_HEIGHT = 4;

    constexpr float CAMERA_LERP = 6;
    constexpr float CAMERA_LOOK_AHEAD_X = 200;
    constexpr float CAMERA_MOVE_THRESHOLD = 0.5;
    constexpr float DEBUG_CAMERA_SPEED = 1500;
    constexpr float DEBUG_LABEL_FONT = 26;
    constexpr float DEBUG_LABEL_OFFSET = 18;
    constexpr float DEBUG_LABEL_FLIP_X = 260;
    constexpr float DEBUG_LABEL_Z = 1000;

    constexpr float BG_FADE_TIME = 0.8;
    constexpr float BG_PARALLAX = 0.2;

    constexpr int SNOW_PARTICLES = 200;
    constexpr float SNOW_SPEED = 70;
    constexpr float SNOW_SPEED_VAR = 30;
    constexpr float SNOW_ANGLE_VAR = 15;
    constexpr float SNOW_LIFE = 15;
    constexpr float SNOW_LIFE_VAR = 3;
    constexpr float SNOW_SIZE = 18;
    constexpr float SNOW_SIZE_VAR = 8;
    constexpr float SNOW_SPIN_VAR = 180;

    constexpr float CAR_SPEED = 700;
    constexpr float LANE_SWITCH_TIME = 0.25;
    constexpr float LANE_GAP = 120;
    constexpr float ICE_WALL_BREAK_CHANCE = 0.7;

    constexpr float VICTORY_DELAY = 1.5;

    constexpr float PLATFORM_TILE_W = 256;
    constexpr float PLATFORM_TILE_H = 64;
    constexpr float PLATFORM_SCALE = 0.5;
    constexpr float ROCK_SPRITE_TOP_PADDING = 13.0f;
    constexpr float ICE_SPRITE_TOP_PADDING = 22.0f;
    constexpr float SPIKES_SCALE = 0.4;
    constexpr float SPIKES_TILE_W = 256;
    constexpr float SPIKES_HEIGHT = 64;
    constexpr float SPIKES_HIT_HEIGHT_RATIO = 0.7;
    constexpr float SPIKES_HIT_INSET_X = 6;
    constexpr float ICE_WALL_SCALE = 0.6;
    constexpr float ICE_WALL_WIDTH = 192 * ICE_WALL_SCALE;
    constexpr float ICE_WALL_HEIGHT = 384 * ICE_WALL_SCALE;
    constexpr float ICE_WALL_SHAKE_TIME = 0.04f;
    constexpr float ICE_WALL_SHAKE_ANGLE = 4.0f;
    constexpr float ICE_WALL_FADE_TIME = 0.18f;
    constexpr float ICICLE_SCALE = 0.6;
    constexpr float PLANK_SCALE = 0.6;
    constexpr float ITEM_SCALE = 0.5;
    constexpr float ITEM_TRIGGER_SIZE = 64.0f;
    constexpr float ITEM_BOB_HEIGHT = 8.0f;
    constexpr float ITEM_BOB_TIME = 0.6f;
    constexpr float ITEM_COLLECT_TIME = 0.15f;
    constexpr float CAMPFIRE_SCALE = 0.8;
    constexpr float CAR_SCALE = 0.5;
    constexpr float WHEEL_SCALE = 0.35;
    constexpr float TREE_SCALE = 0.6;
    constexpr float DECOR_SINK = 3.5;
    constexpr float TENT_BOTTOM_PADDING = 11;
    constexpr float SNOW_PILE_BOTTOM_PADDING = 11;
    constexpr float TREE_BOTTOM_PADDING = 6;
    constexpr float CAMPFIRE_SPRITE_BOTTOM_PADDING = 8;
    constexpr float TENT_SCALE = 0.8;
    constexpr float SNOW_PILE_SCALE = 0.8;
    constexpr int DECOR_Z = -10;
    constexpr int DECOR_TINT = 190;
    constexpr int TUNNEL_Z = -5;
    constexpr int TUNNEL_BG_TINT = 90;
    constexpr int WALL_Z = -4;

    constexpr float HUD_MARGIN = 32;
    constexpr float HUD_GAP = 12;
    constexpr float HUD_ICON_SIZE = 64;
    constexpr float HUD_BAR_W = 300, HUD_BAR_H = 36;
    constexpr float HUD_FILL_W = 292, HUD_FILL_H = 28;
    constexpr float HUD_HINT_FONT = 36, HUD_PAUSE_FONT = 76;
    constexpr float HUD_FADE_TIME = 0.18f;
    constexpr float HUD_MESSAGE_TIME = 2.0f;
    constexpr int HUD_Z = 100;
    constexpr int DEFAULT_FRAME_RATE = 60;
    constexpr float HUD_MENU_BUTTON_W = 252;
    constexpr float HUD_MENU_BUTTON_H = 124;
    constexpr float HUD_MENU_FONT = 30;
    constexpr float HUD_MENU_ICON_SIZE = 128;
    constexpr int DRIVING_CHECKPOINT = 3;
    constexpr float CAMPFIRE_TRIGGER_W = 100.0f, CAMPFIRE_TRIGGER_H = 100.0f;
    constexpr float CAMPFIRE_FLICKER_TIME = 0.3f, CAMPFIRE_FLICKER_SCALE = 1.08f;
    constexpr float FIRST_CAMPFIRE_X = 325.0f, TEST_CAMPFIRE_X = 1500.0f;
    constexpr float DRIVING_START_X = 280.0f, DRIVING_FLOOR_Y = 80.0f;
    constexpr int DRIVING_PREVIEW_TILE_COUNT = 23;
    constexpr float CAR_BODY_W = 320.0f, CAR_BODY_H = 150.0f;
    constexpr float CAR_REAR_WHEEL_X = -110.5f, CAR_FRONT_WHEEL_X = 36.5f;
    constexpr float CAR_WHEEL_RADIUS = 33.6f;
    constexpr float CAR_HEADLIGHT_X = 62.0f, CAR_HEADLIGHT_Y = 79.0f;
    constexpr float CAR_HEADLIGHT_W = 350.0f, CAR_HEADLIGHT_H = 150.0f;
    constexpr int CAR_HEADLIGHT_OPACITY = 180;
}

#endif
