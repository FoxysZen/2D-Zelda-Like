#pragma once
#include <SDL2/SDL_rect.h>

static constexpr uint16_t PLAYER_SIZE = 16;

static constexpr int WORLD_ATLAS_WIDTH = 1024 / 16;
static constexpr int WORLD_ATLAS_HEIGHT = 1024 / 16;

static constexpr SDL_Rect U_WARP_HITBOX = { 0, 0, 16, 8 };
static constexpr SDL_Rect D_WARP_HITBOX = { 0, 12, 16, 8 };
static constexpr SDL_Rect L_WARP_HITBOX = { 0, 0, 8, 16 };
static constexpr SDL_Rect R_WARP_HITBOX = { 8, 0, 8, 16 };
static constexpr SDL_Rect ITEM_HITBOX = { 4, 4, 12, 12 };
static constexpr SDL_Rect SIGN_HITBOX = { -4, -4, 24, 24 };
static constexpr SDL_Rect DAMAGE_HITBOX = { 2, 2, 12, 12 };
static constexpr SDL_Rect CHEST_HITBOX = { 0, 0, 16, 20 };
static constexpr SDL_Rect NORMAL_HITBOX = { 0, 0, 16, 16 };

static constexpr uint16_t SIGN_NORMAL_TILE = 962;
static constexpr uint16_t SIGN_MOSSED_TILE = 963;
static constexpr uint16_t CHEST_NORMAL_TILE = 74;
static constexpr uint16_t CHEST_BOSS_TILE = 80;
static constexpr uint16_t WARP_OPEN_CAVE_GND_TILE = 196; // Ground
static constexpr uint16_t WARP_OPEN_CAVE_WTR_TILE = 772; // Water
static constexpr uint16_t WARP_OPEN_CAVE_MFT_TILE = 324; // Mineshaft
static constexpr uint16_t WARP_OPEN_D_TILE = 542;

// Triggers
static constexpr uint16_t TRAP_TILE = 158;
static constexpr uint16_t CLAY_POT_TILE = 601;
static constexpr uint16_t BUSH_TILE = 10;

// Water tile
static constexpr uint16_t waterFull_TILE = 972;
// Water inside
static constexpr uint16_t waterInsideCornerUL_TILE = 844;
static constexpr uint16_t waterInsideCornerDL_TILE = 908;
static constexpr uint16_t waterInsideCornerUR_TILE = 846;
static constexpr uint16_t waterInsideCornerDR_TILE = 910;
// Water outside
static constexpr uint16_t waterOutsideCornerUL_TILE = 838;
static constexpr uint16_t waterOutsideCornerDL_TILE = 966;
static constexpr uint16_t waterOutsideCornerUR_TILE = 842;
static constexpr uint16_t waterOutsideCornerDR_TILE = 970;
// Water sides
static constexpr uint16_t waterSideU_TILE = 840;
static constexpr uint16_t waterSideL_TILE = 902;
static constexpr uint16_t waterSideR_TILE = 906;
static constexpr uint16_t waterSideD_TILE = 968;

// Flora
static constexpr uint16_t blueFlower_TILE  = 6;
static constexpr uint16_t whiteFlower_TILE = 70;
static constexpr uint16_t redMushroom_TILE = 134;

// Dungeon
static constexpr uint16_t groundFlameTorch_TILE = 20;
static constexpr uint16_t groundLitTorch_TILE = 84;

static constexpr uint16_t alchemicCircleUL_TILE = 24;
static constexpr uint16_t alchemicCircleUR_TILE = 28;
static constexpr uint16_t alchemicCircleDL_TILE = 88;
static constexpr uint16_t alchemicCircleDR_TILE = 92;
