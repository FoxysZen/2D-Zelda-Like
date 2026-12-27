#pragma once
#include "GameFlags.h"
#include "../GlobalEnums.h"
#include "Item.h"
#include <SDL2/SDL_rect.h>
#include <string>

/**
 * @brief Indicates the type of enemy.
 */
enum EnemyType
{
    SLIME,
    SKELLY
};

/**
 * @brief Handles the enemies state, position, and sprite data.
 */
class Enemy
{
    public:
        Enemy() = default;
        Enemy(EnemyType _type, const SDL_Rect &pos);
        ~Enemy();

        /**
         * @brief Updates the animation and position of the enemy.
         * 
         * @param deltaTime The deltaTime.
         */
        void update(float deltaTime);
        /**
         * @brief Updates the sprite of the enemy.
         */
        void updateSprite();
        /**
         * @brief Selects a free enemy or changes the oldest to match the new.
         * 
         * @param _type     The type of enemy to spawn.
         * @param _pos      The in world position of the enemy.
         * @param _flag     The flag of the enemy.
         * @param _puzzleId The id of the puzzle.
         */
        void spawn(EnemyType _type, const SDL_Rect &_position, AnyFlag _flag, 
                   uint8_t _puzzleId);
        /**
         * @brief Moves the enemy in a certain direction.
         * 
         * @param dirX      Horizontal amount.
         * @param dirY      Vertical amount.
         * @param deltaTime Time between frames.
         */
        void move(float dirX, float dirY, float deltaTime);
        /**
         * @brief Applies knock back to the enemy.
         * 
         * @param _posX X position of the player.
         * @param _posY Y position of the player.
         */
        void knockBack(int _posX, int _posY);

        /**
         * @brief Gets the current sprite position.
         * 
         * @return const SDL_Rect with the current position of the sprite in the atlas.
         */
        const SDL_Rect getSpritePos() const;
        /**
         * @brief Gets the position of the shadow in the atlas.
         * 
         * @return const SDL_Rect*.
         */
        const SDL_Rect *getShadowPos() const;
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
        const SDL_Rect *getMapCollider() const;
        /**
         * @brief Gets the collider where the enemy can receive damage.
         * 
         * @return constant pointer to SDL_Rect.
         */
        const SDL_Rect *getHurtBox() const;
        /**
         * @brief Gets the collider where the enemy can hurt the player.
         * 
         * @return constant pointer to SDL_Rect.
         */
        const SDL_Rect *getHitBox() const;
        /**
         * @brief Gets the following radius of the enemy.
         * 
         * @return int.
         */
        int getFollowingRadius() const;
        /**
         * @brief Gets the Type of the enemy.
         * 
         * @return EnemyType.
         */
        EnemyType getType() const;
        /**
         * @brief Get the Flag of the enemy.
         * 
         * @return AnyFlag.
         */
        AnyFlag getFlag() const;
        /**
         * @brief Gets the Atlas Name of the enemy.
         * 
         * @return Constant pointer to the std:string.
         */
        const std::string *getAtlasName() const;
        /**
         * @brief Gets the attack hitbox.
         * 
         * @return Constant SDL_Rect.
         */
        const SDL_Rect getAttackHitbox() const;
        /**
         * @brief Gets the size of the sprites of the enemy.
         * 
         * @return int
         */
        int getSpriteSize() const;
        /**
         * @brief Returns the direction the enemy is looking at.
         * 
         * @return Enum Direction.
         */
        Direction getDirection() const;
        /**
         * @brief Returns the current state of the enemy.
         * 
         * @return StateMachine The state.
         */
        StateMachine getState() const;
        /**
         * @brief Gets the Attack Damage of the enemy.
         * 
         * @return int amount of attack damage.
         */
        int getAttackDmg() const;
        /**
         * @brief Gets the current animation rate for the enemy.
         * 
         * @return float 
         */
        float getAnimationRate() const;
        /**
         * @brief Gets the Drop of the enemy.
         * 
         * @return ItemType.
         */
        ItemType getDrop() const;

        /**
         * @brief Checks if the enemy is alive.
         * 
         * @return true if the health is > 0, otherwise false.
         */
        bool isAlive() const;
        /**
         * @brief Checks if the enemy is active.
         * 
         * @return true if it is, otherwise false.
         */
        bool isActive() const;
        /**
         * @brief Returns if the enemy is attacking.
         * 
         * @return true if StateMachine::ATTACKING, otherwise false.
         */
        bool isAttacking() const;

        /**
         * @brief Sets the State of the enemy.
         * 
         * @param newDir The new State of the enemy.
         */
        void setState(StateMachine newState);
        /**
         * @brief Sets the enemy as the new value of active.
         * 
         * @param _active The new state of active.
         */
        void setActive(bool _active);

        /**
         * @brief Substracts amount to the enemy health.
         * 
         * @param amount The amount of damage received.
         *
         * @return true if the enemy dies, otherwise false.
         */
        bool takeDamage(int amount);
        /**
         * @brief Adds amount to the enemy health.
         * 
         * @param amount The amount of health recovered.
         */
        void heal(int amount);

        /**
         * @brief Sets the Position X of the enemy.
         * 
         * @param _x New x pos.
         */
        void setPositionX(int _x);
        /**
         * @brief Sets the Position Y of the enemy.
         * 
         * @param _x New Y pos.
         */
        void setPositionY(int _y);

    private:
        /**
         * @brief Sets the Default Stats for the type of enemy selected.
         * 
         * @param type The type of enemy.
         */
        void setDefaultStats(EnemyType type);

        uint8_t SPRITE_SIZE = 16;

        // Logic
        SDL_Rect position = { 32, 32, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect collision = { 3, 10, 10, 5 }; // Map collision
        SDL_Rect hurtBox = { 1, 2, 14, 13 }; // Receive damage
        SDL_Rect hitBox = { 4, 8, 8, 6 }; // Contact damage
        int followingRadius = 48;
        uint8_t puzzleId = 0;
        float rawPosX = 32.0f, rawPosY = 32.0f;
        float subX = 0.0f, subY = 0.0f;
        float speed = 30.0f; // px/s
        float movementTimer = 0.0f;
        float idleTime = 1.5f;
        float movingTime = 1.0f;
        float wanderDirX = 0.0f;
        float wanderDirY = 0.0f;

        bool active = false;

        EnemyType type = EnemyType::SLIME;
        AnyFlag flag;

        // Stats
        int health = 4;
        int maxHealth = 4;
        int attackDamage = 1;
        int defense = 0;
        ItemType drop = ItemType::DROP;

        // Knock Back
        float knockDirX = 0.0f;
        float knockDirY = 0.0f;
        float knockBackTimer = 0.0f;
        float knockBackDuration = 0.25f; // 2 frames of 0.125s
        float knockBackSpeed = 100.0f;
        
        // Attack
        int attackReach = 8;
        int attackThickness = 16;

        int animationFrame = 0;

        StateMachine state = StateMachine::IDLE;
        Direction direction = Direction::FRONT;

        // Graphics
        std::string currentAtlas = "assets/characters/slimeAtlas.png";
        SDL_Rect spritePos = { 0, 0, 16, 16 };

        const SDL_Rect ENEMY_SHADOW = { 64, 0, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect ENEMY_GUARD = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect ENEMY_WALK = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect ENEMY_PRE_ATTACK = { 64, 0, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect ENEMY_ATTACK = { 0, 64, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect ENEMY_DEFEAT = { 0, 32, SPRITE_SIZE, SPRITE_SIZE };
        SDL_Rect ENEMY_KNOCK_BACK = { 0, 32, SPRITE_SIZE, SPRITE_SIZE };

        uint8_t GUARD_FRAMES = 4;
        uint8_t WALK_FRAMES = 4;
        uint8_t PRE_ATTACK_FRAMES = 4;
        uint8_t ATTACK_FRAMES = 4;
        uint8_t DEFEAT_FRAMES = 5;
        uint8_t KNOCK_BACK_FRAMES = 2;
};