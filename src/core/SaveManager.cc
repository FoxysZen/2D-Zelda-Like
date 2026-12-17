#include "SaveManager.h"
#include "Player.h"
#include <fcntl.h>
#include <fstream>
#include <SDL2/SDL_filesystem.h>
#include <iostream>
#include <unistd.h>

namespace SaveManager
{
    std::string getSaveFilePath(const std::string &filename)
    {
        char* prefPath = SDL_GetPrefPath("NoruLegacyy", "ZeldaLike");
        if (!prefPath)
        {
            return filename; 
        }

        std::string fullPath = std::string(prefPath) + filename;
        SDL_free(prefPath);

        return fullPath;
    }

    bool save(const SaveData &data, const std::string &filename)
    {
        std::string fullPath = getSaveFilePath(filename);
        std::ofstream file(fullPath);

        if (!file.is_open())
        {
            std::cout << "Error: Could not open save file for writing: " 
                << fullPath << std::endl;
            return false;
        }

        // Location
        file << "mapName=" << data.mapName << '\n';
        file << "posX=" << data.position.x << '\n';
        file << "posY=" << data.position.y << '\n';

        // Stats
        switch (data.dir)
        {
        case FRONT:
            file << "dir=" << DIR_FRONT << '\n';
            break;
        case LEFT:
            file << "dir=" << DIR_LEFT << '\n';
            break;
        case RIGHT:
            file << "dir=" << DIR_RIGHT << '\n';
            break;
        case BACK:
            file << "dir=" << DIR_BACK << '\n';
            break;
        }
        file << "health=" << data.health << '\n';
        file << "maxHealth=" << data.maxHealth << '\n';
        file << "attackDamage=" << data.attackDamage << '\n';
        file << "defense=" << data.defense << '\n';
        file << "rupees=" << data.rupees << '\n';

        // Flags
        file << "missions=" << data.missions.to_string() << '\n';
        file << "chests=" << data.chests.to_string() << '\n';
        file << "objects=" << data.objects.to_string() << '\n';
        file << "doors=" << data.doors.to_string() << '\n';

        return true;
    }

    bool load(SaveData &outData, const std::string &filename)
    {
        std::string fullPath = getSaveFilePath(filename);
        std::ifstream file(fullPath);

        if (!file.is_open())
        {
            return false;
        }

        std::string line;
        while (std::getline(file, line))
        {
            std::size_t sep = line.find('=');
            if (sep == std::string::npos) continue;

            std::string key = line.substr(0, sep);
            std::string value = line.substr(sep + 1);

            if (key == "mapName")
                outData.mapName = value;
            else if (key == "posX")
                outData.position.x = std::stoi(value);
            else if (key == "posY")
                outData.position.y = std::stoi(value);
            else if (key == "dir")
            {
                if (value == DIR_FRONT)
                    outData.dir = Direction::FRONT;
                else if (value == DIR_LEFT)
                    outData.dir = Direction::LEFT;
                else if (value == DIR_RIGHT)
                    outData.dir = Direction::RIGHT;
                else if (value == DIR_BACK)
                    outData.dir = Direction::BACK;
            }
            else if (key == "health")
                outData.health = std::stoi(value);
            else if (key == "maxHealth")
                outData.maxHealth = std::stoi(value);
            else if (key == "attackDamage")
                outData.attackDamage = std::stoi(value);
            else if (key == "defense")
                outData.defense = std::stoi(value);
            else if (key == "rupees")
                outData.rupees = std::stoi(value);
            else if (key == "missions")
                outData.missions = std::bitset<32>(value);
            else if (key == "chests")
                outData.chests = std::bitset<32>(value);
            else if (key == "objects")
                outData.objects = std::bitset<32>(value);
            else if (key == "doors")
                outData.doors = std::bitset<32>(value);
        }

        return true;
    }

    bool exists(const std::string &filename)
    {
        int fd = open(getSaveFilePath(filename).c_str(), O_RDONLY);

        if (fd < 0) return false;
        else close(fd);

        return true;
    }

    void deleteSave(const std::string &filename)
    {
        if (!exists(filename)) return;

        std::remove(getSaveFilePath(filename).c_str());
    }

    void setDefault(SaveData &outData)
    {
        outData.mapName = "testDungeon";
        outData.position = { 96, 96, 16, 16 };
        outData.dir = Direction::FRONT;
        outData.health = 12;
        outData.maxHealth = 12;
        outData.attackDamage = 4;
        outData.defense = 0;
        outData.rupees = 0;
        outData.missions = 0;
        outData.chests = 0;
        outData.doors = 0;
    }
}
