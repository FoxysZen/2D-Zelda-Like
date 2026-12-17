#pragma once
#include "Player.h"
#include <SDL2/SDL_rect.h>
#include <bitset>
#include <string>

#define DIR_FRONT "front"
#define DIR_LEFT "left"
#define DIR_RIGHT "right"
#define DIR_BACK "back"

/**
 * @brief Struct that stores all the data important.
 */
struct SaveData
{
    // Location
    std::string mapName;
    SDL_Rect position;
    // Stats
    Direction dir;
    int health;
    int maxHealth;
    int attackDamage;
    int defense;
    int rupees;
    // Flags
    std::bitset<32> missions;
    std::bitset<32> chests;
    std::bitset<32> objects;
    std::bitset<32> doors;
};

/**
 * @brief Handles all the operations with the save files.
 */
namespace SaveManager
{
    /**
     * @brief Gets the save file path.
     * 
     * @param filename The name of the saveFile
     * @return std::string Save file path
     */
    std::string getSaveFilePath(const std::string &filename);
    /**
     * @brief Saves the data on the save file.
     * 
     * @param data     The data struct with the data to save.
     * @param filename The name of the save file.
     * @return true if it saved the data, on erro false.
     */
    bool save(const SaveData &data, const std::string &filename);
    /**
     * @brief Loads the save file in the outData struct.
     * 
     * @param outData  The variable where the data will be stored.
     * @param filename The name of the save file to load.
     * @return true if the save file could be loaded, on error false.
     */
    bool load(SaveData &outData, const std::string &filename);
    /**
     * @brief Check if the file exists.
     * 
     * @param filename The name of the file to check.
     * @return true if it exists, otherwise false.
     */
    bool exists(const std::string &filename);
    /**
     * @brief Deletes the information in a save file.
     * 
     * @param filename The name of the file to delete.
     */
    void deleteSave(const std::string &filename);

    /**
     * @brief Sets the default values of a new save file.
     * 
     * @param outData The data to be defaulted.
     */
    void setDefault(SaveData &outData);
}
