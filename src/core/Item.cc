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
        if (hasAnimation) updateAnimation();
        floatTimer -= FLOAT_INTERVAL;

        if (offsetPosY <= -5) floatUp = false;
        else if (offsetPosY >= 0) floatUp = true;

        if (floatUp) --offsetPosY;
        else ++offsetPosY;
    }
}

void Item::spawn(ItemType _type, const SDL_Rect &_position)
{
    type = _type;
    setSprite();
    position = _position;
    pickable = true;
    hasAnimation = isAnimated();
    bigShadow = isBigShadow();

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

bool Item::isAnimated() const
{
    switch (type)
    {
    case HEART_CONTAINER:
    case SWORD:
    case RUPEE:
        return true;
    
    case HEART:
    case JAM:
        return false;
    }

    return false;
}

bool Item::isBigShadow() const
{
    switch (type)
    {
    // Big items
    case HEART_CONTAINER:
    case SWORD:
        return true;
    
    // Small items
    case HEART:
    case RUPEE:
    case JAM:
        return false;
    }

    return true;
}

void Item::updateAnimation()
{
    ++animationFrame;

    if (animationFrame >= IDLE_FRAMES)
    {
        animationFrame = 0;
    }
}

void Item::setSprite()
{
    switch (type)
    {
    case HEART_CONTAINER:
        spritePos = { 0, 16, 16, 16 };
        break;
    case SWORD:
        spritePos = { 0, 0, 16, 16 };
        break;
    case HEART:
        spritePos = { 0, 32, 16, 16 };
        break;
    case RUPEE:
        spritePos = { 0, 0, 16, 16 };
        break;
    case JAM:
        spritePos = { 0, 0, 16, 16 };
        break;
    }
}
