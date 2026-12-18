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
#include "UiManager.h"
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
         * @param size 0 small, 1 medium.
         */
        void drawText(const std::string &text, int x, int y, int size);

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
        UiManager ui;

        int scale;
        int screenWidth, screenHeight;

        Atlas currentMapAtlas = OVER_WORLD_01;

        std::unordered_map<std::string, SDL_Texture*> atlases;
};
