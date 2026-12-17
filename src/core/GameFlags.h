#pragma once
#include <variant>

/**
 * @brief Has the flags for its bitset in a SaveData struct.
 */
enum class MissionFlag
{
    KILL_ENEMIES,
    DUNGEON_01,
    COUNT
};
enum class ChestFlag
{
    D01_ENTRY,
    D01_DORM,
    COUNT
};
enum class ObjectFlag
{
    HC_01,
    HC_02,
    HAS_SWORD,
    HAS_SWORD_UPGRADE,
    HAS_SHIELD,
    HAS_ROLL,
    COUNT
};
enum class DoorFlag
{
    D01_MAIN, 
    D01_BOSS,
    COUNT
};

using AnyFlag = std::variant<std::monostate,
                                MissionFlag,
                                ChestFlag,
                                ObjectFlag,
                                DoorFlag
                            >;
