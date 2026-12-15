#include "Item.h"

Item::Item(SDL_Rect &_spritePos, SDL_Rect &_position, bool _pickable)
{
    spritePos = _spritePos;
    position = _position;
    pickable = _pickable;
}

Item::~Item() {}

void Item::updateItem(float deltaTime)
{
    floatTimer += deltaTime;

    if (floatTimer >= FLOAT_INTERVAL)
    {
        floatTimer -= FLOAT_INTERVAL;

        if (offsetPosY >= 5) floatUp = false;
        else if (offsetPosY <= 0) floatUp = true;

        if (floatUp) ++offsetPosY;
        else --offsetPosY;
    }
}

void Item::spawn(ItemType _type, const SDL_Rect &_spritePos, 
                 const SDL_Rect &_position)
{
    type = _type;
    spritePos = _spritePos;
    position = _position;
    pickable = true;

    floatTimer = 0.0f;
    offsetPosY = 0;
    floatUp = true;
    animationFrame = 0;
}

const SDL_Rect Item::getSpritePos() const
{
    SDL_Rect pos = spritePos;
    pos.x += animationFrame * SPRITE_SIZE;

    return pos;
}

const SDL_Rect *Item::getPosition() const
{
    return &position;
}

const SDL_Rect *Item::getCollider() const
{
    return &collision;
}

int Item::getOffset() const
{
    return offsetPosY;
}

ItemType Item::getType() const
{
    return type;
}

void Item::setPickable(bool _pickable)
{
    pickable = _pickable;
}

bool Item::isPickable() const
{
    return pickable;
}

void Item::updateAnimation()
{
    ++animationFrame;

    if (animationFrame >= IDLE_FRAMES)
    {
        animationFrame = 0;
    }
}
