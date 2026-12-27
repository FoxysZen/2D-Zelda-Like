#pragma once
#include <SDL2/SDL_rect.h>
#include <cstdint>
#include "../GlobalEnums.h"
#include <string>
#include <utility>
#include <vector>

// Forward declaration
struct SaveData;

/**
 * @brief Handles the player's state, position, and sprite data.
 */
class Player
{
    public:
        Player();
        ~Player();

        /**
         * @brief Initializes the player's initial position and sprite coordinates.
         * 
         * @param _pos The spawn position in world space.
         * @param _col The collision dimensions.
         * @param data The data struct with the stats.
         * @return 0 if no errors occur, otherwise 1.
         */
        int init(const SDL_Rect &_pos, const SDL_Rect &_col, 
                 const SaveData &data);

        /**
         * @brief Moves the player in a certain direction.
         * 
         * @param dirX      Horizontal amount.
         * @param dirY      Vertical amount.
         * @param deltaTime Time between frames.
         */
        void move(float dirX, float dirY, float deltaTime);
        /**
         * @brief Applies knock back to the player.
         * 
         * @param _dmgPosX X position of the source of the knock back.
         * @param _dmgPosY Y position of the source of the knock back.
         */
        void knockBack(int _dmgPosX, int _dmgPosY);
        /**
         * @brief Updates the sprite of the animation.
         */
        void updateSprite();
        /**
         * @brief Updates logic of the player.
         *
         * @param deltaTime Time between frames.
         */
        void update(float deltaTime);

        /**
         * @brief Returns if the player is attacking.
         * 
         * @return true if StateMachine::ATTACKING.
         */
        bool isAttacking() const;

        /**
         * @brief Gets the current world position of the player.
         * 
         * @return The current SDL_Rect position.
         */
        const SDL_Rect *getPosition() const;
        /**
         * @brief Gets the Collision bounds of the player.
         * 
         * @return Constant pointer to the Rect
         */
        const SDL_Rect *getCollision() const;
        /**
         * @brief Gets the SDL_Rect of the position of the sprite of the player.
         * 
         * @return The current SDL_Rect sprite.
         */
        const SDL_Rect getSpritePos() const;
        /**
         * @brief Gets the position of the shadow in the atlas.
         * 
         * @return const SDL_Rect*.
         */
        const SDL_Rect *getShadowPos() const;
        /**
         * @brief Gets the Atlas Name of the player.
         * 
         * @return Constant pointer to the std:string.
         */
        std::string getAtlasName() const;
        /**
         * @brief Get the Sword Hitbox
         * 
         * @return Constant SDL_Rect
         */
        const SDL_Rect getSwordHitbox() const;
        /**
         * @brief Gets the current animation rate for the player.
         * 
         * @return float 
         */
        float getAnimationRate() const;
        /**
         * @brief Gets the Sword Sprite Offset for a direction and a frame.
         * 
         * @return Constant pointer to a std::pair<int, int>
         */
        const std::pair<int, int> *getSwordSpriteOffset() const;
        /**
         * @brief Gets the size of the sprites of the player.
         * 
         * @return int
         */
        int getSpriteSize() const;
        /**
         * @brief Returns the direction the player is looking at.
         * 
         * @return constant enum Direction.
         */
        Direction getDirection() const;
        /**
         * @brief Returns the current state of the player.
         * 
         * @return StateMachine The state.
         */
        StateMachine getState() const;
        /**
         * @brief Gets the current Health of the player
         * 
         * @return int.
         */
        int getHealth() const;
        /**
         * @brief Gets the current max Health of the player
         * 
         * @return int.
         */
        int getMaxHealth() const;
        /**
         * @brief Gets the Attack Damage of the player.
         * 
         * @return int.
         */
        int getAttackDmg() const;
        /**
         * @brief Gets the Rupee Counter.
         * 
         * @return int.
         */
        int getRupeeCounter() const;

        /**
         * @brief Sets the new world position of the player.
         * 
         * @param newPos The new SDL_Rect position of the player.
         */
        void setPosition(const SDL_Rect &newPos);
        /**
         * @brief Sets the new X world position of the player.
         * 
         * @param _x The X coordinate of the new position.
         */
        void setPositionX(int _x);
        /**
         * @brief Sets the new Y world position of the player.
         * 
         * @param _x The Y coordinate of the new position.
         */
        void setPositionY(int _y);
        /**
         * @brief Sets the State of the player
         * 
         * @param newDir The new State of the player.
         */
        void setState(StateMachine newState);
        /**
         * @brief Sets the Direction of the player
         * 
         * @param newDir The new direction where its looking at.
         */
        void setDirection(Direction newDir);

        /**
         * @brief Substracts amount to the Player health.
         * 
         * @param amount          The amount of damage received.
         * @param getInvulnerable Set invulnerability after the damage.
         */
        void takeDamage(int amount, bool getInvulnerable);
        /**
         * @brief Adds amount to the Player health.
         * 
         * @param amount The amount of health recovered.
         */
        void heal(int amount);
        /**
         * @brief Adds 4 health points (one heart) to the player max health.
         */
        void addHeart();
        /**
         * @brief Adds an amount of rupees.
         *
         * @param amount The amount of rupees to add.
         */
        void addRupee(int amount);

        /**
         * @brief Updates data parameters related to the player.
         */
        void updateData(SaveData &saveData);

    private:
        const uint8_t SPRITE_SIZE = 16;

        // Stats
        int health = 12; // 3 hearts, each 4 parts
        int maxHealth = 12; // Current maximum
        int maxGameHealth = 80; // Max obtainable health (20 hearts)
        int attackDamage = 4;
        int defense = 0;
        int rupees = 0;

        // Logic
        SDL_Rect spritePos = { 0, 0, 16, 16 };
        SDL_Rect position = { 32, 32, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect collision = { 3, 10, 10, 5 };
        float rawPosX = 32.0f, rawPosY = 32.0f;
        float subX = 0.0f, subY = 0.0f;
        float speed = 90.0f; // px/s
        float slowDown = 0.75f;
        float invulnerabilityTimer = 0.0f;
        bool invulnerable = false;

        // Knock Back
        float knockDirX = 0.0f;
        float knockDirY = 0.0f;
        float knockBackTimer = 0.0f;
        float knockBackDuration = 0.25f; // 2 frames of 0.125s
        float knockBackSpeed = 100.0f;
        
        // Attack
        int attackReach = 16;
        int attackThickness = 32;
        const std::vector<std::pair<int, int>> swordSpriteOffsetFront = {
            { -9, -6 },
            { -9,  1 },
            { -9,  1 },
            { -9,  1 }
        };
        const std::vector<std::pair<int, int>> swordSpriteOffsetLeft = {
            { -5, -8 },
            { -8, -8 },
            { -8, -8 },
            { -8, -8 }
        };
        const std::vector<std::pair<int, int>> swordSpriteOffsetRight = {
            { -5, -8 },
            { -8, -8 },
            { -8, -8 },
            { -8, -8 }
        };
        const std::vector<std::pair<int, int>> swordSpriteOffsetBack = {
            { -5, -10 },
            { -8, -16 },
            { -8, -16 },
            { -8, -16 }
        };

        int animationFrame = 0;

        // Not const so so that the appearance can be changed in-game.
        std::string currentAtlas = "assets/characters/playerAtlas.png";

        StateMachine state = IDLE;
        Direction direction = FRONT;

        const SDL_Rect PLAYER_SHADOW = { 112, 0, SPRITE_SIZE, SPRITE_SIZE };
        const SDL_Rect PLAYER_IDLE = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
        const SDL_Rect PLAYER_WALK = { 0, 32, SPRITE_SIZE, SPRITE_SIZE };
        const SDL_Rect PLAYER_DEFEAT = { 0, 48, SPRITE_SIZE, SPRITE_SIZE };
        const SDL_Rect PLAYER_ATTACK = { 0, 64, SPRITE_SIZE, SPRITE_SIZE };
        const SDL_Rect PLAYER_ITEM_HOLD = { 64, 0, SPRITE_SIZE, SPRITE_SIZE };

        const uint8_t IDLE_FRAMES = 4;
        const uint8_t WALK_FRAMES = 4;
        const uint8_t DEFEAT_FRAMES = 6;
        const uint8_t ATTACK_FRAMES = 4;
        const uint8_t ITEM_HOLD_FRAMES = 3;
        const uint8_t KNOCK_BACK_FRAMES = 2;
};