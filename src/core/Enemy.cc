#include "Enemy.h"

Enemy::Enemy(EnemyType _type, const SDL_Rect &pos)
{
    type = _type;
    position = pos;

    setDefaultStats(type);
}

Enemy::~Enemy() {}

void Enemy::update(float deltaTime)
{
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

    updateSprite();
}

void Enemy::updateSprite()
{
    if (state == StateMachine::DEFEATED)
    {
        if (animationFrame < DEFEAT_FRAMES - 1)
        {
            ++animationFrame;
        }
        return; // Freeze on last frame
    }

    ++animationFrame;

    int maxFrames = 1;
    
    if (state == StateMachine::WALKING ||
        state == StateMachine::FOLLOWING)
    {
        maxFrames = WALK_FRAMES;
    }
    else if (state == StateMachine::IDLE)
    {
        maxFrames = GUARD_FRAMES;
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


void Enemy::spawn(EnemyType _type, const SDL_Rect &_position, AnyFlag _flag)
{
    type = _type;
    position = _position;
    flag = _flag;

    setDefaultStats(type);
}

void Enemy::move(float dirX, float dirY, float deltaTime)
{
    if (state == StateMachine::KNOCK_BACK) return;

    if (dirX != 0.0f || dirY != 0.0f)
    {
        setState(StateMachine::WALKING);
    }
    else
    {
        setState(StateMachine::IDLE);
        return;
    }

    float actualSpeed = speed;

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

void Enemy::knockBack(int _posX, int _posY)
{
    if (state == StateMachine::KNOCK_BACK ||
        state == StateMachine::DEFEATED)
    {
        return;
    }

    knockDirX = static_cast<float>(position.x - _posX);
    knockDirY = static_cast<float>(position.y - _posY);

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

const SDL_Rect *Enemy::getSpritePos() const
{
    return &spritePos;
}

const SDL_Rect *Enemy::getPosition() const
{
    return &position;
}

const SDL_Rect *Enemy::getCollider() const
{
    return &collision;
}

EnemyType Enemy::getType() const
{
    return type;
}

AnyFlag Enemy::getFlag() const
{
    return flag;
}

const std::string *Enemy::getAtlasName() const
{
    return &currentAtlas;
}

const SDL_Rect Enemy::getAttackHitbox() const
{
    SDL_Rect attackHitbox;

    const int footCenterX = 8; // collision local x
    const int footCenterY = 12; // collision local y

    switch (direction)
    {
        case Direction::FRONT:
            attackHitbox.x = footCenterX - (attackThickness / 2);
            attackHitbox.y = footCenterY;
            attackHitbox.w = attackThickness;
            attackHitbox.h = attackReach;
            break;

        case Direction::BACK:
            attackHitbox.x = footCenterX - (attackThickness / 2);
            attackHitbox.y = footCenterY - attackReach;
            attackHitbox.w = attackThickness;
            attackHitbox.h = attackReach;
            break;

        case Direction::LEFT:
            attackHitbox.x = footCenterX - attackReach;
            attackHitbox.y = footCenterY - (attackThickness / 2);
            attackHitbox.w = attackReach;
            attackHitbox.h = attackThickness;
            break;

        case Direction::RIGHT:
            attackHitbox.x = footCenterX;
            attackHitbox.y = footCenterY - (attackThickness / 2);
            attackHitbox.w = attackReach;
            attackHitbox.h = attackThickness;
            break;
    }

    return attackHitbox;
}

int Enemy::getSpriteSize() const
{
    return SPRITE_SIZE;
}

Direction Enemy::getDirection() const
{
    return direction;
}

StateMachine Enemy::getState() const
{
    return state;
}

int Enemy::getAttackDmg() const
{
    return attackDamage;
}

bool Enemy::isAlive() const
{
    return health > 0;
}

bool Enemy::isActive() const
{
    return active;
}

bool Enemy::isAttacking() const
{
    return state == StateMachine::ATTACKING;
}

void Enemy::setState(StateMachine newState)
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

void Enemy::takeDamage(int amount)
{
    health -= amount;
    if (health <= 0)
    {
        health = 0;
        setState(StateMachine::DEFEATED);
    }
}

void Enemy::heal(int amount)
{
    health += amount;
    if (health > maxHealth)
    {
        health = maxHealth;
    }
}

void Enemy::setDefaultStats(EnemyType type)
{
    state = StateMachine::IDLE;
    direction = Direction::FRONT;
    active = true;

    collision = { 3, 8, 10, 7 };
    speed = 80;
    health = 4;
    maxHealth = 4;
    attackDamage = 1;
    defense = 0;
    attackReach = 8;
    attackThickness = 16;
    currentAtlas = "assets/characters/slimeAtlas.png";
    spritePos = { 0, 0, 16, 16 };

    SPRITE_SIZE = 16;

    Enemy_GUARD = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
    Enemy_WALK = { 0, 32, SPRITE_SIZE, SPRITE_SIZE };
    Enemy_PRE_ATTACK = { 64, 0, SPRITE_SIZE, SPRITE_SIZE };
    Enemy_ATTACK = { 0, 64, SPRITE_SIZE, SPRITE_SIZE };
    Enemy_DEFEAT = { 0, 48, SPRITE_SIZE, SPRITE_SIZE };

    GUARD_FRAMES = 4;
    WALK_FRAMES = 4;
    PRE_ATTACK_FRAMES = 4;
    ATTACK_FRAMES = 4;
    DEFEAT_FRAMES = 6;
    KNOCK_BACK_FRAMES = 2;

    switch (type)
    {
    case SLIME:
        speed = 60;
        break;
    case SKELLY:
      break;
    }
}
