#pragma once
#include <SDL2/SDL_rect.h>
#include <string>

#define ITEM_ATLAS "assets/itemAtlas.png"

/**
 * @brief Identifies the type of item.
 */
enum ItemType
{
    HEART_CONTAINER,
    HEART,
    RUPEE,
    SWORD,
    JAM
};

class Item
{
    public:
        Item() = default;
        Item(SDL_Rect &_spritePos, SDL_Rect &_position, bool _pickable);
        ~Item();
        
        /**
         * @brief Updates the animation and position of the item (if the item is in parabola).
         * 
         * @param deltaTime The deltaTime.
         */
        void updateItem(float deltaTime);
        /**
         * @brief Selects a free item or changes the oldest to match the new.
         * 
         * @param _type         The type of item to spawn.
         * @param _position     The in world position of the item.
         */
        void spawn(ItemType _type, const SDL_Rect &_position);

        /**
         * @brief Gets the current sprite position.
         * 
         * @return const SDL_Rect with the current position of the sprite in the atlas.
         */
        const SDL_Rect getSpritePos() const;
        /**
         * @brief Gets the position.
         * 
         * @return constant pointer to SDL_Rect.
         */
        const SDL_Rect *getPosition() const;
        /**
         * @brief Gets the Collider.
         * 
         * @return constant pointer to SDL_Rect.
         */
        const SDL_Rect *getCollider() const;
        /**
         * @brief Gets the Y offset position.
         * 
         * @return int.
         */
        int getOffset() const;
        /**
         * @brief Gets the Type of the item.
         * 
         * @return ItemType.
         */
        ItemType getType() const;
        
        /**
         * @brief Sets the visibility of the item.
         * 
         * @param _visible The state of the new visibility.
         */
        void setVisibility(bool _visible);
        /**
         * @brief Sets the pickability of the item.
         * 
         * @param _pickable The state of the new pickability.
         */
        void setPickable(bool _pickable);

        /**
         * @brief Check if the item is pickable.
         * 
         * @return true if pickable, otherwise false.
         */
        bool isPickable() const;
        /**
         * @brief Checks if the item has animation.
         * 
         * @return True if the item has 4 frame animation, otherwise false and 
         *         sets to 1 frame animation.
         */
        bool isAnimated() const;
        /**
         * @brief Checks if the item is big.
         * 
         * @return true if it is big, otherwise false.
         */
        bool isBigShadow() const;

    private:
        
        /**
         * @brief Updates the sprite of the item.
         */
        void updateAnimation();
        /**
         * @brief Sets the Sprite of the item based on the type
         */
        void setSprite();

        // Graphics
        std::string currentAtlas = "assets/itemAtlas.png";
        SDL_Rect spritePos = { 0, 0, 16, 16 };

        // Logic
        SDL_Rect position = { 32, 32, 16, 16 };
        SDL_Rect collision = { 0, 0, 16, 16 };
        float rawPosX = 32.0f, rawPosY = 32.0f;
        bool pickable = false;

        ItemType type = ItemType::HEART;

        // Animation
        int animationFrame = 0;
        int offsetPosY = 0;
        bool floatUp = true;
        bool hasAnimation = false;
        bool bigShadow = false;
        static constexpr uint8_t SPRITE_SIZE = 16;
        uint8_t IDLE_FRAMES = 4;
        float floatTimer = 0.0f;
        static constexpr float FLOAT_INTERVAL = 0.125f;
};
