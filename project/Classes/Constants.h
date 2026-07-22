//
//  Constants.h
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#ifndef Constants_h
#define Constants_h

#include "cocos2d.h"

namespace Constants
{
    // -------------------------------------------------------------------------
    // Screen
    // -------------------------------------------------------------------------

    constexpr float SCREEN_WIDTH  = 960.0f;
    constexpr float SCREEN_HEIGHT = 640.0f;

    // -------------------------------------------------------------------------
    // Background
    // -------------------------------------------------------------------------

    constexpr float BACKGROUND_R = 0.02f;
    constexpr float BACKGROUND_G = 0.06f;
    constexpr float BACKGROUND_B = 0.16f;

    // -------------------------------------------------------------------------
    // Path
    // -------------------------------------------------------------------------

    constexpr float PATH_WIDTH = 45.0f;

    constexpr float PATH_R = 0.72f;
    constexpr float PATH_G = 0.72f;
    constexpr float PATH_B = 0.72f;

    // -------------------------------------------------------------------------
    // Path Waypoints
    // -------------------------------------------------------------------------

    constexpr float WAYPOINT_A_X = 40.0f;
    constexpr float WAYPOINT_A_Y = 390.0f;

    constexpr float WAYPOINT_1_X = 280.0f;
    constexpr float WAYPOINT_1_Y = 390.0f;

    constexpr float WAYPOINT_2_X = 280.0f;
    constexpr float WAYPOINT_2_Y = 270.0f;

    constexpr float WAYPOINT_3_X = 700.0f;
    constexpr float WAYPOINT_3_Y = 270.0f;

    constexpr float WAYPOINT_4_X = 700.0f;
    constexpr float WAYPOINT_4_Y = 445.0f;

    constexpr float WAYPOINT_B_X = 920.0f;
    constexpr float WAYPOINT_B_Y = 445.0f;

    // -------------------------------------------------------------------------
    // Point A / Point B
    // -------------------------------------------------------------------------

    constexpr float ENDPOINT_RADIUS = 30.0f;

    // Point A - Green
    constexpr float POINT_A_R = 0.20f;
    constexpr float POINT_A_G = 0.70f;
    constexpr float POINT_A_B = 0.30f;

    // Point B - Red
    constexpr float POINT_B_R = 0.85f;
    constexpr float POINT_B_G = 0.15f;
    constexpr float POINT_B_B = 0.15f;

    // -------------------------------------------------------------------------
    // Player State
    // -------------------------------------------------------------------------

    constexpr int STARTING_LIVES  = 20;
    constexpr int STARTING_MONEY  = 100;
    constexpr int STARTING_SCORE  = 0;

    // -------------------------------------------------------------------------
    // Enemy
    // -------------------------------------------------------------------------

    constexpr float ENEMY_SIZE = 18.0f;
    constexpr int ENEMY_STARTING_HEALTH = 3;

    constexpr float ENEMY_SPEED = 70.0f;
    constexpr float ENEMY_SPAWN_INTERVAL = 2.0f;

    constexpr float ENEMY_R = 0.95f;
    constexpr float ENEMY_G = 0.20f;
    constexpr float ENEMY_B = 0.15f;

    constexpr int ENEMY_SCORE_REWARD = 1;
    constexpr int ENEMY_MONEY_REWARD = 10;

    // -------------------------------------------------------------------------
    // Tower
    // -------------------------------------------------------------------------

    constexpr int TOWER_COST = 50;

    constexpr float TOWER_RADIUS = 20.0f;
    constexpr float TOWER_MIN_DISTANCE = 50.0f;

    constexpr float TOWER_FIRE_INTERVAL = 0.6f;

    constexpr float TOWER_R = 0.10f;
    constexpr float TOWER_G = 0.45f;
    constexpr float TOWER_B = 0.95f;

    // -------------------------------------------------------------------------
    // Tower Barrel
    // -------------------------------------------------------------------------

    constexpr float TOWER_BARREL_LENGTH = 28.0f;
    constexpr float TOWER_BARREL_WIDTH = 8.0f;

    constexpr float TOWER_BARREL_OFFSET = 12.0f;

    // -------------------------------------------------------------------------
    // Tower Placement Preview
    // -------------------------------------------------------------------------

    constexpr float PREVIEW_ALPHA = 0.45f;

    // Valid placement preview - Green
    constexpr float PREVIEW_VALID_R = 0.20f;
    constexpr float PREVIEW_VALID_G = 0.90f;
    constexpr float PREVIEW_VALID_B = 0.30f;

    // Invalid placement preview - Red
    constexpr float PREVIEW_INVALID_R = 0.95f;
    constexpr float PREVIEW_INVALID_G = 0.20f;
    constexpr float PREVIEW_INVALID_B = 0.20f;

    // -------------------------------------------------------------------------
    // Projectile
    // -------------------------------------------------------------------------

    constexpr float PROJECTILE_RADIUS = 6.0f;
    constexpr float PROJECTILE_SPEED = 450.0f;

    constexpr int PROJECTILE_DAMAGE = 1;

    constexpr float PROJECTILE_R = 1.0f;
    constexpr float PROJECTILE_G = 0.85f;
    constexpr float PROJECTILE_B = 0.10f;

    // -------------------------------------------------------------------------
    // UI
    // -------------------------------------------------------------------------

    constexpr float UI_MARGIN = 30.0f;

    constexpr float BUY_BUTTON_WIDTH  = 360.0f;
    constexpr float BUY_BUTTON_HEIGHT = 86.0f;

    constexpr float BUY_BUTTON_CENTER_X = SCREEN_WIDTH * 0.5f;
    constexpr float BUY_BUTTON_CENTER_Y = 70.0f;

    constexpr float UI_FONT_SIZE = 32.0f;
    constexpr float GAME_OVER_FONT_SIZE = 52.0f;
    constexpr float GAME_OVER_SCORE_FONT_SIZE = 32.0f;
    constexpr float RESTART_FONT_SIZE = 24.0f;

    // Bottom UI exclusion zone.
    //
    // A tower must not be placed in this region.
    //
    // The button is centered around Y = 70 with height 86,
    // so the button occupies approximately Y = 27 to Y = 113.
    //
    // We add additional spacing around it.
    constexpr float UI_EXCLUSION_MIN_Y = 135.0f;

    // -------------------------------------------------------------------------
    // Game Over
    // -------------------------------------------------------------------------

    constexpr float GAME_OVER_CENTER_X = SCREEN_WIDTH * 0.5f;
    constexpr float GAME_OVER_CENTER_Y = SCREEN_HEIGHT * 0.5f;

    // -------------------------------------------------------------------------
    // Gameplay Timing
    // -------------------------------------------------------------------------

    constexpr float GAME_OVER_RESTART_DELAY = 0.0f;

    // -------------------------------------------------------------------------
    // Mouse / Aim
    // -------------------------------------------------------------------------

    constexpr float DEFAULT_AIM_X = SCREEN_WIDTH * 0.5f;
    constexpr float DEFAULT_AIM_Y = SCREEN_HEIGHT * 0.5f;

    // -------------------------------------------------------------------------
    // Utility
    // -------------------------------------------------------------------------

    constexpr float EPSILON = 0.0001f;
}

#endif /* Constants_h */
