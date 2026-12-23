#include "UiManager.h"

UiManager::UiManager(int width, int height)
{
    screenWidth = width;
    screenHeight = height;
    rupeePos = { screenWidth - 13, screenHeight - 13, TILE_SIZE, TILE_SIZE };
}

UiManager::~UiManager() {}

const SDL_Rect *UiManager::getHealthPos()
{
    return &healthPos;
}

const SDL_Rect *UiManager::getHealthSpritePos()
{
    return &healthSprite;
}

const SDL_Rect *UiManager::getRupeePos()
{
    return &rupeePos;
}

const SDL_Rect *UiManager::getRupeeSpritePos()
{
    return &rupeeSprite;
}
