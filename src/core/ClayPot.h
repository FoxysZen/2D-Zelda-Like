#pragma once
#include <SDL2/SDL_rect.h>

/**
 * @brief Handles the logic of a clay pot.
 */
class ClayPot
{
    public:
        ClayPot();
        ~ClayPot();

        /**
         * @brief Initializes a clay pot in a certain position.
         * 
         * @param _pos      The position of the clay pot in the map.
         * @param _width    Width of the atlas.
         * @param _tileSize Tilesize of the atlas.
         */
        void init(const SDL_Rect &_pos, int _width, int _tileSize);
        /**
         * @brief Updates the sprites if needed.
         *
         * @param deltaTime Time between frames.
         */
        void update(float deltaTime);

        /**
         * @brief Gets the sprite of the clay pot.
         * 
         * @return SDL_Rect 
         */
        SDL_Rect getSpritePos() const;
        /**
         * @brief Get the Position of the clay pot.
         * 
         * @return SDL_Rect 
         */
        const SDL_Rect *getPosition() const;
        /**
         * @brief Checks if the clay pot is active.
         * 
         * @return true if is active, otherwise false.
         */
        bool isActive() const;

        /**
         * @brief Starts the break animation.
         */
        void startBreakAnim();

    private:
        bool active = false;

        SDL_Rect position;
        int width, tileSize;

        float animTimer = 0.0f;
        float animRate = 0.125f;
        int frame = 0;
        const int totalFrames = 3;
};