#include "UiManager.h"

UiManager::UiManager() {}

UiManager::~UiManager() {}

const SDL_Rect *UiManager::getHealthPos()
{
    return &healthPos;
}

const SDL_Rect *UiManager::getHealthSpritePos()
{
    return &healthSprite;
}
