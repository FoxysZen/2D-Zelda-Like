#pragma once

/**
 * @brief Indicates direction.
 */
enum Direction
{
    FRONT,
    LEFT,
    RIGHT,
    BACK
};

/**
 * @brief Generic State Machine.
 */
enum StateMachine
{
    IDLE,
    WALKING,
    FOLLOWING,
    DEFEATED,
    PRE_ATTACK,
    ATTACKING,
    ITEM_HOLD,
    SWIM,
    SWIMMING,
    KNOCK_BACK
};
