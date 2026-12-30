#pragma once
#include "Camera.h"
#include <cstdint>
#include <functional>
#include "../input/InputManager.h"
#include <iostream>
#include "ClayPot.h"
#include "Enemy.h"
#include "Item.h"
#include "PhysicsSystem.h"
#include "Player.h"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_scancode.h>
#include <SDL2/SDL_stdinc.h>
#include <string>
#include "ClayPot.h"
#include "SaveManager.h"
#include "Tilemap.h"
#include "Trigger.h"
#include <sys/types.h>
#include <unordered_set>
#include <vector>

#define ELEGANT_BOX "assets/UI/dialogue_box/dialogue_box_elegant.png"
#define SIGN_BOX "assets/UI/dialogue_box/dialogue_box_sign.png"
#define SIGN_MOSS_BOX "assets/UI/dialogue_box/dialogue_box_sign_moss.png"
#define SIGN_WOOD_BOX "assets/UI/dialogue_box/dialogue_box_sign_wood.png"
#define SIGN_WOOD_MOSS_BOX "assets/UI/dialogue_box/dialogue_box_sign_wood_moss.png"

/**
 * @brief Handles all core game logic, state updates, and main loop flags.
 */
class GameLogic
{
    public:
        GameLogic();
        ~GameLogic();

        /**
         * @brief Initializes the tilemap, player and the camera, as well as the variables.
         */
        void init(int _scale, int _screenWidth, int _screenHeight, 
                  InputManager &_inputManager);
        /**
         * @brief Updates the game state, entities, and logic for the current frame.
         * 
         * @param _deltaTime The time between frames.
         */
        void update(const float &_deltaTime);
        /**
         * @brief Updates the movement of the enemies respect to the player.
         */
        void updateEnemies();
        /**
         * @brief Calculates when the animations have to change sprite.
         */
        void updateAnimations();
        /**
         * @brief Loads a level by the name.
         * 
         * @param levelName The name of the level
         */
        void loadLevel(const std::string &levelName);
        /**
         * @brief Sets the player state in PlayerStateMachine::ATTACKING
         */
        void startAttack();

        /**
         * @brief Gets the pointer to the Player object.
         * 
         * @return constant pointer to the Player.
         */
        const Player *getPlayer();
        /**
         * @brief Gets the TileMap object.
         * 
         * @return Constant pointer to the Tilemap.
         */
        const Tilemap *getTileMap();
        /**
         * @brief Gets the Camera object.
         * 
         * @return Constant pointer to the Camera.
         */
        const Camera *getCamera();
        /**
         * @brief Gets the vector of objects of the current map.
         * 
         * @return const std::vector<TriggerZone>*
         */
        const std::vector<TriggerZone> *getObjectMap() const;
        /**
         * @brief Get the Current Text.
         * 
         * @return const std::string.
         */
        const std::string getCurrentText() const;
        /**
         * @brief Gets the current Dialogue Box Name.
         * 
         * @return const std::string.
         */
        const std::string getDialogueBoxName() const;
        /**
         * @brief Gets the temporal Items Pool.
         * 
         * @return constant pointer to std::array<Item, 256>.
         */
        const std::array<Item, 256> *getItemPool() const;
        /**
         * @brief Gets the permanent Items Pool.
         * 
         * @return constant pointer to std::array<Item, 128>.
         */
        const std::array<Item, 128> *getPermItemPool() const;
        /**
         * @brief Gets the Clay Pot Pool.
         * 
         * @return const std::array<ClayPot, 32>* 
         */
        const std::array<ClayPot, 32> *getClayPotPool() const;
        /**
         * @brief Gets the Enemy Pool.
         * 
         * @return constant pointer to std::array<Enemy, 16>.
         */
        const std::array<Enemy, 32> *getEnemyPool() const;
        /**
         * @brief Gets the Key Item position.
         * 
         * @return int.
         */
        int getKeyItemPos() const;

        /**
         * @brief Checks if the main loop is currently active.
         * 
         * @return True if the game is running, false if it should stop.
         */
        bool isRunning() const;
        /**
         * @brief Checks if the game is in debug mode.
         * 
         * @return True if debugMode is true.
         */
        bool isInDebugMode() const;
        /**
         * @brief Checks if there is text visible in the screen.
         * 
         * @return true if any text box should be visible.
         */
        bool textBoxVisible() const;
        /**
         * @brief Sets the game running status to control the main loop.
         * 
         * @param value True to keep the loop active, false to signal game exit.
         */
        void setRunning(bool value);

        /**
         * @brief Moves the player in the direction passed.
         * 
         * @param dirX Horizontal movement.
         * @param dirY Vertical movement.
         */
        void handlePlayerMovement(float dirX, float dirY);

    private:
        /**
         * @brief Initializes the Player object.
         */
        void initPlayer();
        /**
         * @brief Stores the trigger in the triggerGrid.
         * 
         * @param trigger The pointer to the trigger to be stored.
         */
        void registerTriggerInGrid(TriggerZone *trigger);
        /**
         * @brief Checks if the player has triggered any collider.
         */
        void checkTriggerCollisions();
        /**
         * @brief Checks if an action key is being pressed.
         * 
         * @param action The name of the action.
         * @return true if the key/s are pressed, otherwise false.
         */
        bool checkKeyPressed(const std::string &action);
        /**
         * @brief Creates a trigger from objectData.
         * 
         * @param data     The objectData with the trigger information.
         * @param i        The position of the object in the vector.
         * @return TriggerZone
         */
        TriggerZone createTriggerFromData(const ObjectData &data, size_t i);
        /**
         * @brief Creates 2 triggers. One for the particles and one for attack.
         * 
         * @param i        The position of the bush in the vector.
         * @param width    The width of the map.
         * @param tileSize The size of the tiles of the map.
         * @param oneShot  One execution trigger.
         * @return TriggerZone 
         */
        TriggerZone createBushTrigger(int i, int width, int tileSize,
                                      bool oneShot);
        /**
         * @brief Create a Chest Trigger.
         * 
         * @param i        The position of the chest in the vector.
         * @param width    The width of the map.
         * @param tileSize The size of the tiles of the map.
         * @param item     Type of item to drop.
         * @return TriggerZone 
         */
        TriggerZone createChestTrigger(int i, int width, int tileSize, 
                                       ItemType item);
        /**
         * @brief Creates a clay pot Trigger.
         * 
         * @param i        The position of the clay pot in the vector.
         * @param width    The width of the map.
         * @param tileSize The size of the tiles of the map.
         * @param clayPot  The clay pot assigned to this trigger.
         * @return TriggerZone 
         */
        TriggerZone createClayPotTrigger(int i, int width, int tileSize,
                                         ClayPot &clayPot);
        /**
         * @brief Updates the stats of the game accordingly to the item obtained.
         * 
         * @param type The type of the item.
         */
        void updateStats(ItemType type);
        /**
         * @brief Adds a temporal item in the itemPool
         * 
         * @param type The type of the item.
         * @param pos  The world position of the item.
         * @param src  The SourceItem of the item.
         * @param flag The flag of the item.
         */
        void addTemporalItem(ItemType type, const SDL_Rect &pos, 
                             SourceItem src, AnyFlag flag);
        /**
         * @brief Adds a permanent item in the permanentItemPool.
         * 
         * @param type The type of the item.
         * @param pos  The world position of the item.
         * @param src  The SourceItem of the item.
         * @param flag The flag of the item.
         */
        void addPermanentItem(ItemType type, const SDL_Rect &pos, 
                             SourceItem src, AnyFlag flag);
        /**
         * @brief Adds an enemy in the enemyPool.
         * 
         * @param type     The type of the enemy.
         * @param pos      The world position of the enemy.
         * @param flag     The flag of the enemy.
         * @param puzzleId The id of the puzzle.
         */
        void addEnemy(EnemyType type, const SDL_Rect &pos, AnyFlag flag, 
                      uint8_t puzzleId);

        /**
         * @brief Action that prints a msg in the textBox.
         * 
         * @param msg The message that will be shown.
         */
        void showMessage(const std::string &msg);
        /**
         * @brief Test action that prints a msg in the terminal.
         * 
         * @param msg The message that will be shown in the terminal.
         */
        void showConsoleMessage(const std::string &msg) const;

        /**
         * @brief Updates the data in saveData.
         */
        void updateSavedData();
        /**
         * @brief Sets the selected flag.
         * 
         * @param _flag Flag to be setted.
         */
        void setFlag(const AnyFlag &_flag);

        bool running;
        bool debugMode = false;
        int scale = 1;
        float deltaTime;

        int screenWidth, screenHeight;

        Camera camera;
        PhysicsSystem physics;
        Player player;
        Tilemap tilemap;
        InputManager *input;

        SaveData saveData;
        std::string saveFileSelected = "devFile.xd";

        // Animations
        float bgRateAnimation = 0.2f;
        float playerRateAnimation = 0.125f;
        float bgTimer = 0.0f;
        float playerTimer = 0.0f;
        float enemyTimer = 0.0f;

        std::vector<TriggerZone> triggers;
        std::vector<std::vector<TriggerZone*>> triggerGrid;
        bool mapChanged = false;
        std::string nextMapName;
        SDL_Rect nextSpawnPos;

        // UI
        std::string currentText = "";
        bool textBoxVisibility = false;
        bool isPlayerReading = false;
        std::string dialogueBox = ELEGANT_BOX;
        int holdItemIdx = 255;

        // Items
        std::array<Item, 128> permanentItemPool;
        std::array<Item, 256> itemPool;
        uint8_t itemPoolIdx = 0;
        uint8_t permanentItemPoolIdx = 0;

        std::array<ClayPot, 32> clayPotPool;
        int potIdx = 0;

        // Enemies
        std::array<Enemy, 32> enemyPool;
        uint8_t enemyPoolIdx = 0;

        std::unordered_set<Enemy *> attackedEnemies;
};
