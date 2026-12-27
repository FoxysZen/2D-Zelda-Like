#include "Player.h"
#include "SaveManager.h"
#include <cmath>

Player::Player() {}

Player::~Player() {}

int Player::init(const SDL_Rect &_pos, const SDL_Rect &_col,
                 const SaveData &data)
{
    spritePos = { 0, 16, 16, 16 };
    position = _pos;
    position.w = SPRITE_SIZE;
    position.h = SPRITE_SIZE;
    rawPosX = _pos.x;
    rawPosY = _pos.y;
    collision = _col;

    direction = data.dir;

    health = data.health;
    maxHealth = data.maxHealth;
    attackDamage = data.attackDamage;
    defense = data.defense;
    rupees = data.rupees;

    return 0;
}

void Player::move(float dirX, float dirY, float deltaTime)
{
    if (state == StateMachine::KNOCK_BACK) return;

    if (dirX != 0.0f || dirY != 0.0f)
    {
        if (state != StateMachine::SWIM)
        {
            setState(StateMachine::WALKING);
        }
    }
    else
    {
        setState(StateMachine::IDLE);
        return;
    }

    float actualSpeed = speed;
    if (state == StateMachine::SWIMMING)
    {
        actualSpeed *= slowDown;
    }

    if (dirX != 0.0f)
    {
        rawPosX += dirX * actualSpeed * deltaTime + subX;
        position.x = static_cast<int>(std::round(rawPosX));
    }

    if (dirY != 0.0f)
    {
        rawPosY += dirY * actualSpeed * deltaTime + subY;
        position.y = static_cast<int>(std::round(rawPosY));
    }
}

void Player::knockBack(int _dmgPosX, int _dmgPosY)
{
    if (state == StateMachine::KNOCK_BACK ||
        state == StateMachine::DEFEATED ||
        invulnerable)
    {
        return;
    }

    knockDirX = static_cast<float>(position.x - _dmgPosX);
    knockDirY = static_cast<float>(position.y - _dmgPosY);

    float length = std::sqrt(knockDirX * knockDirX + knockDirY * knockDirY);
    if (length > 0.0001f)
    {
        knockDirX /= length;
        knockDirY /= length;
    }
    else
    {
        knockDirX = 0.0f;
        knockDirY = 1.0f;
    }

    knockBackTimer = knockBackDuration;
    setState(StateMachine::KNOCK_BACK);
}


void Player::updateSprite()
{
    if (state == StateMachine::DEFEATED)
    {
        if (animationFrame < DEFEAT_FRAMES - 1)
        {
            ++animationFrame;
        }
        return; // Freeze on last frame
    }
    else if (state == StateMachine::ITEM_HOLD)
    {
        if (animationFrame < ITEM_HOLD_FRAMES - 1)
        {
            ++animationFrame;
        }
        return; // Freeze on last frame
    }

    ++animationFrame;

    int maxFrames = 1;
    
    if (state == StateMachine::WALKING)
    {
        maxFrames = WALK_FRAMES;
    }
    else if (state == StateMachine::IDLE)
    {
        maxFrames = IDLE_FRAMES;
    }
    else if (state == StateMachine::DEFEATED)
    {
        maxFrames = DEFEAT_FRAMES;
    }
    else if (state == StateMachine::ATTACKING)
    {
        maxFrames = ATTACK_FRAMES;
    }
    else if (state == StateMachine::KNOCK_BACK)
    {
        maxFrames = KNOCK_BACK_FRAMES;
    }

    if (animationFrame >= maxFrames)
    {
        animationFrame = 0;
        if (state != StateMachine::KNOCK_BACK)
        {
            state = StateMachine::IDLE;
        }
    }
}

void Player::update(float deltaTime)
{
    invulnerabilityTimer -= deltaTime;
    if (invulnerabilityTimer <= 0)
    {
        invulnerable = false;
    }

    if (state == StateMachine::KNOCK_BACK)
    {
        knockBackTimer -= deltaTime;

        rawPosX += knockDirX * knockBackSpeed * deltaTime;
        rawPosY += knockDirY * knockBackSpeed * deltaTime;

        position.x = static_cast<int>(std::round(rawPosX));
        position.y = static_cast<int>(std::round(rawPosY));

        if (knockBackTimer <= 0.0f)
        {
            knockBackTimer = 0.0f;
            setState(StateMachine::IDLE);
        }
    }
}

bool Player::isAttacking() const
{
    bool attacking = false;

    if (state == StateMachine::ATTACKING &&
        animationFrame < ATTACK_FRAMES - 1)
    {
        attacking = true;
    }

    return attacking;
}

const SDL_Rect *Player::getPosition() const
{
    return &position;
}

const SDL_Rect *Player::getCollision() const
{
    return &collision;
}

const SDL_Rect Player::getSpritePos() const
{
    SDL_Rect pos = {0, 0, 0, 0};
    int frames = 1;

    if (state == StateMachine::WALKING)
    {
        pos = PLAYER_WALK;
        frames = WALK_FRAMES;
    }
    else if (state == StateMachine::IDLE)
    {
        pos = PLAYER_IDLE;
        frames = IDLE_FRAMES;
    }
    else if (state == StateMachine::DEFEATED ||
             state == StateMachine::KNOCK_BACK)
    {
        pos = PLAYER_DEFEAT;
        frames = DEFEAT_FRAMES;
    }
    else if (state == StateMachine::ATTACKING)
    {
        pos = PLAYER_ATTACK;
        frames = ATTACK_FRAMES;
    }
    else if (state == StateMachine::ITEM_HOLD)
    {
        pos = PLAYER_ITEM_HOLD;
        frames = ITEM_HOLD_FRAMES;
        pos.x += animationFrame * SPRITE_SIZE;
        return pos;
    }

    if (direction == Direction::LEFT || direction == Direction::RIGHT)
    {
        pos.x += 1 * SPRITE_SIZE * frames;
    }
    else if (direction == Direction::BACK)
    {
        pos.x += 2 * SPRITE_SIZE * frames;
    }

    pos.x += animationFrame * SPRITE_SIZE;
    return pos;
}

const SDL_Rect *Player::getShadowPos() const
{
    return &PLAYER_SHADOW;
}

std::string Player::getAtlasName() const
{
    return currentAtlas;
}

const SDL_Rect Player::getSwordHitbox() const
{
    SDL_Rect swordHitbox;

    const int footCenterX = 8; // collision x
    const int footCenterY = 12; // collision y

    switch (direction)
    {
        case Direction::FRONT:
            swordHitbox.x = footCenterX - (attackThickness / 2);
            swordHitbox.y = footCenterY;
            swordHitbox.w = attackThickness;
            swordHitbox.h = attackReach;
            break;

        case Direction::BACK:
            swordHitbox.x = footCenterX - (attackThickness / 2);
            swordHitbox.y = footCenterY - attackReach;
            swordHitbox.w = attackThickness;
            swordHitbox.h = attackReach;
            break;

        case Direction::LEFT:
            swordHitbox.x = footCenterX - attackReach;
            swordHitbox.y = footCenterY - (attackThickness / 2);
            swordHitbox.w = attackReach;
            swordHitbox.h = attackThickness;
            break;

        case Direction::RIGHT:
            swordHitbox.x = footCenterX;
            swordHitbox.y = footCenterY - (attackThickness / 2);
            swordHitbox.w = attackReach;
            swordHitbox.h = attackThickness;
            break;
    }

    return swordHitbox;
}

float Player::getAnimationRate() const
{
    float rate = 0.125f;

    switch (state)
    {
        default:
            rate = 0.125f;
            break;
    }

    return rate;
}

const std::pair<int, int> *Player::getSwordSpriteOffset() const
{
    const std::pair<int, int> *offset;

    if (direction == Direction::FRONT)
    {
        offset = &swordSpriteOffsetFront[animationFrame];
    }
    else if (direction == Direction::RIGHT)
    {
        offset = &swordSpriteOffsetRight[animationFrame];
    }
    else if (direction == Direction::LEFT)
    {
        offset = &swordSpriteOffsetLeft[animationFrame];
    }
    else if (direction == Direction::BACK)
    {
        offset = &swordSpriteOffsetBack[animationFrame];
    }

    return offset;
}

int Player::getSpriteSize() const
{
    return SPRITE_SIZE;
}

Direction Player::getDirection() const
{
    return direction;
}

StateMachine Player::getState() const
{
    return state;
}

int Player::getHealth() const
{
    return health;
}

int Player::getMaxHealth() const
{
    return maxHealth;
}

int Player::getAttackDmg() const
{
    return attackDamage;
}

int Player::getRupeeCounter() const
{
    return rupees;
}

void Player::setPosition(const SDL_Rect &newPos)
{
    position = newPos;

    // Prevents destroying the player dimensions
    if (newPos.w > 0)
    {
        position.w = newPos.w;
    }
    if (newPos.h > 0)
    {
        position.h = newPos.h;
    }

    rawPosX = static_cast<float>(newPos.x);
    rawPosY = static_cast<float>(newPos.y);
}

void Player::setPositionX(int _x)
{
    position.x = _x;
    rawPosX = static_cast<float>(_x);
}

void Player::setPositionY(int _y)
{
    position.y = _y;
    rawPosY = static_cast<float>(_y);
}

void Player::setState(StateMachine newState)
{
    if (state != newState)
    {
        if (state == StateMachine::KNOCK_BACK && knockBackTimer > 0.0f &&
            newState != StateMachine::DEFEATED)
        {
            return;
        }
        // No state change while attacking (Except death).
        if (isAttacking() && newState != StateMachine::DEFEATED)
        {
            return;
        }

        if (state == StateMachine::DEFEATED && health <= 0)
        {
            return;
        }

        state = newState;
        animationFrame = 0;
    }
}

void Player::setDirection(Direction newDir)
{
    direction = newDir;
}

void Player::takeDamage(int amount, bool getInvulnerable)
{
    if (invulnerable) return;

    if (getInvulnerable)
    {
        invulnerable = true;
        invulnerabilityTimer = 1.0f;
    }
    health -= amount;
    if (health <= 0) // Defeated
    {
        health = 0;
        setState(StateMachine::DEFEATED);
    }
}
void Player::heal(int amount)
{
    health += amount;
    if (health > maxHealth)
    {
        health = maxHealth;
    }
}

void Player::addHeart()
{
    if (maxHealth + 4 <= maxGameHealth) maxHealth += 4;
    health = maxHealth;
}

void Player::addRupee(int amount)
{
    rupees += amount;
}

void Player::updateData(SaveData &saveData)
{
    saveData.position = position;
    saveData.dir = direction;
    saveData.health = health;
    saveData.maxHealth = maxHealth;
    saveData.attackDamage = attackDamage;
    saveData.defense = defense;
    saveData.rupees = rupees;
}
