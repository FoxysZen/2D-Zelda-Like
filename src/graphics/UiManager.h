#pragma once
#include <SDL2/SDL_rect.h>
#include <cstdint>

#define UI_ATLAS "assets/UI/itemsUiAtlas.png"

/**
 * @brief Stores all the data for the ui elements.
 */
class UiManager
{
    public:
        UiManager();
        ~UiManager();

        /**
         * @brief Returns the position of the health ui element.
         * 
         * @return Constant pointer to SDL_Rect.
         */
        const SDL_Rect *getHealthPos();
        /**
         * @brief Gets the health sprite position.
         * 
         * @return Constant pointer to SDL_Rect.
         */
        const SDL_Rect *getHealthSpritePos();

        static constexpr uint8_t TILE_SIZE = 9;
        
    private:
        SDL_Rect healthPos = { 4, 4, TILE_SIZE, TILE_SIZE };
        SDL_Rect healthSprite = { 0, 0, TILE_SIZE, TILE_SIZE };
};
