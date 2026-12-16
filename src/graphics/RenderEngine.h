#pragma once
#include <SDL2/SDL_pixels.h>
#include <algorithm>
#include <cstddef>
#include "../core/GameLogic.h"
#include <cstdint>
#include "Font.h"
#include <iostream>
#include "LevelManager.h"
#include <ostream>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <unordered_map>

constexpr SDL_Rect SMALL_SHADOW { 16, 32, 16, 16 };
constexpr SDL_Rect BIG_SHADOW { 32, 32, 16, 16 };

enum Atlas
{
    OVER_WORLD_01,
    DUNGEON_01
};

/**
 * @brief Handles window creation, SDL renderer setup, and drawing operations.
 */
class RenderEngine
{
    public:
        RenderEngine();
        ~RenderEngine();

        /**
         * @brief Initializes de RendererEngine and creates a window.
         * 
         * @param title The title of the window.
         * @param width Base width of the window in pixels.
         * @param height Base height of the window in pixels.
         * @param _scale Scale factor applied to width and height.
         * @return 0 if initialization succeeded, 1 if an SDL error occurred.
         */
        int init(const char *title, int width, int height, int _scale);
        /**
         * @brief Destroys the renderer, window, and cleans up SDL resources.
         */
        void quit();

        /**
         * @brief Loads a texture atlas and stores it in the vector of atlases.
         * 
         * @param texture The name of the texture atlas file.
         * @return 0 if loading succeeded, -1 if an SDL error occurred.
         */
        int loadTexture(const std::string &texture);

        /**
         * @brief Renders the current game state to the window.
         * 
         * @param game Pointer to the GameLogic object containing the state to draw.
         */
        void render(GameLogic *game);

        /**
         * @brief Draws a text in (x,y) coordinate with certain colours.
         * 
         * @param text The text to be written.
         * @param x    X coordinate of the text.
         * @param y    Y coordinate of the text.
         */
        void drawText(const std::string &text, int x, int y);

    private:
        /**
         * @brief Draws the hitbox of a SDL_Rect with a specific colo.
         * 
         * @param worldHitbox The hitbox to be drawn.
         * @param camera      The Camera object.
         * @param color       A SDL_Color.
         */
        void drawHitbox(const SDL_Rect &worldHitbox, const Camera &camera, 
                        SDL_Color color) const;
        /**
         * @brief Checks if the tile is a 2 frame animation or a 4 one.
         * 
         * @param tileId The id of the tile to check.
         * @return True if the tile is 2 frame animation, otherwise false.
         */
        bool is2FrameAnimation(uint16_t tileId) const;
        /**
         * @brief Checks if the tile has animation.
         * 
         * @param tileId The id of the tile.
         * @return int 1 if has animation, otherwise 0.
         */
        int hasAnimation(uint16_t tileId) const;
        /**
         * @brief Sets the current map atlas enum.
         * 
         * @param s The name of the current atlas png.
         */
        void setMapAtlas(const std::string &s);
        /**
         * @brief Parses the string into tokens that Font can read.
         * 
         * @param s Text to parse.
         * @return Vector with each token of the text.
         */
        std::vector<std::string> parseText(const std::string &s) const;
        
        SDL_Window *window;
        SDL_Renderer *renderer;
        Font font;

        int scale;
        int screenWidth, screenHeight;

        Atlas currentMapAtlas = OVER_WORLD_01;

        std::unordered_map<std::string, SDL_Texture*> atlases;

        // Tile IDs
        // Water tile
        static constexpr uint16_t waterFull = 252;
        // Water inside
        static constexpr uint16_t waterInsideCornerUL = 220;
        static constexpr uint16_t waterInsideCornerDL = 236;
        static constexpr uint16_t waterInsideCornerUR = 222;
        static constexpr uint16_t waterInsideCornerDR = 238;
        // Water outside
        static constexpr uint16_t waterOutsideCornerUL = 214;
        static constexpr uint16_t waterOutsideCornerDL = 246;
        static constexpr uint16_t waterOutsideCornerUR = 218;
        static constexpr uint16_t waterOutsideCornerDR = 250;
        // Water sides
        static constexpr uint16_t waterSideU = 216;
        static constexpr uint16_t waterSideL = 230;
        static constexpr uint16_t waterSideR = 234;
        static constexpr uint16_t waterSideD = 248;

        // Flora
        static constexpr uint16_t blueFlower  = 6;
        static constexpr uint16_t whiteFlower = 22;
        static constexpr uint16_t redMushroom = 38;
        static constexpr uint16_t bush = 10;
        static constexpr uint16_t cutBush = 41;

        // Dungeon
        static constexpr uint16_t groundFlameTorch = 4;
        static constexpr uint16_t groundLitTorch = 20;

        static constexpr uint16_t alchemicCircleUL = 8;
        static constexpr uint16_t alchemicCircleUR = 12;
        static constexpr uint16_t alchemicCircleDL = 24;
        static constexpr uint16_t alchemicCircleDR = 28;

        // Hitboxes
        // Interactable (Blue)
        static constexpr uint16_t SIGN_NORMAL = 242;
        static constexpr uint16_t SIGN_MOSSED = 243;
        static constexpr uint16_t CHEST = 26;
        static constexpr uint16_t WARP_OPEN_CAVE_GND =  52; // Ground
        static constexpr uint16_t WARP_OPEN_CAVE_WTR = 196; // Water
        static constexpr uint16_t WARP_OPEN_CAVE_MFT =  84; // Mineshaft
        // Damage (Red)
        static constexpr uint16_t TRAP = 27;
};
