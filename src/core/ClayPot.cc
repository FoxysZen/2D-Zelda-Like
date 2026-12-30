#include "ClayPot.h"
#include "../graphics/TileIds.h"

ClayPot::ClayPot() {}

ClayPot::~ClayPot() {}

void ClayPot::init(const SDL_Rect &_pos, int _width, int _tileSize)
{
    position = _pos;
    width = _width;
    tileSize = _tileSize;
    active = true;
}

void ClayPot::update(float deltaTime)
{
    if (frame >= totalFrames)
    {
        active = false;
    }
    else if (frame > 0)
    {
        animTimer += deltaTime;
        if (animTimer >= animRate)
        {
            animTimer = 0.0f;
            ++frame;
        }
    }
}

SDL_Rect ClayPot::getSpritePos() const
{
    return {
        ((CLAY_POT_TILE + frame) % width) * tileSize,
        ((CLAY_POT_TILE + frame) / width) * tileSize,
        tileSize,
        tileSize
    };
}

const SDL_Rect *ClayPot::getPosition() const
{
    return &position;
}

bool ClayPot::isActive() const
{
    return active;
}

void ClayPot::startBreakAnim()
{
    frame = 1;
}
