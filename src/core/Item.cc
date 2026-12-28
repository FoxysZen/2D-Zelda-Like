#include "Item.h"
#include "../graphics/Dialogues.h"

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

        if (offsetPosY <= -4) floatUp = false;
        else if (offsetPosY >= 0) floatUp = true;

        if (floatUp) --offsetPosY;
        else ++offsetPosY;
    }
}

void Item::spawn(ItemType _type, const SDL_Rect &_position, SourceItem _src,
                 AnyFlag _flag)
{
    type = _type;
    flag = _flag;
    setSprite();
    position = _position;
    pickable = true;
    hasAnimation = isAnimated();
    bigShadow = isBigShadow();
    source = _src;

    floatTimer = 0.0f;
    offsetPosY = 0;
    animationFrame = 0;
    
    float width = 4.0f;
    float frecX = 0.07f;
    float frecY = 0.11f;
    
    float phase = (position.x * frecX) + (position.y * frecY);
    
    floatUp = std::cos(phase) >= 0.0f;
    offsetPosY = std::sin(phase) * width;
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

AnyFlag Item::getFlag() const
{
    return flag;
}

const std::string *Item::getMsg() const
{
    switch (type)
    {
    case HEART_PIECE:
        return &MSG_HEART_PIECE_EN;
    case HEART_CONTAINER:
        return &MSG_HEART_CONTAINER_EN;
    case HEART:
        return &MSG_HEART_EN;
    case RUPEE:
        return &MSG_RUPEE_EN;
    case RUPEE_PINK:
        return &MSG_RUPEE_PINK_EN;
    case SWORD:
        return &MSG_SWORD_EN;
    case JAM:
        return &MSG_JAM_EN;
    case DROP:
        return &MSG_UNK_EN;
      break;
    }

    return &MSG_UNK_EN;
}

void Item::setPickable(bool _pickable)
{
    pickable = _pickable;
}

void Item::setCollision(const SDL_Rect *collider)
{
    collision = *collider;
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
    case HEART_PIECE:
    case SWORD:
        return true;
    
    case RUPEE:
    case RUPEE_PINK:
    case HEART:
    case JAM:
    case DROP:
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
    case HEART_PIECE:
    case SWORD:
        return true;
    
    // Small items
    case HEART:
    case RUPEE:
    case RUPEE_PINK:
    case JAM:
    case DROP:
        return false;
    }

    return true;
}

bool Item::isKeyItem() const
{
    // || check_save_file(type) to check if its a new item.+
    return source == CHEST_ITEM || type == ItemType::HEART_CONTAINER;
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
    case HEART_PIECE:
        spritePos = { 0, 0, 16, 16 };
        break;
    case SWORD:
        spritePos = { 0, 0, 16, 16 };
        break;
    case HEART:
    case DROP:
        spritePos = { 0, 32, 16, 16 };
        break;
    case RUPEE:
        spritePos = { 0, 48, 16, 16 };
        break;
    case RUPEE_PINK:
        spritePos = { 16, 48, 16, 16 };
        break;
    case JAM:
        spritePos = { 0, 0, 16, 16 };
        break;
    }
}
