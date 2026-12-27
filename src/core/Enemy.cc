#include "Enemy.h"
#include "Item.h"
#include <cmath>

Enemy::Enemy(EnemyType _type, const SDL_Rect &pos)
{
    type = _type;
    position = pos;

    setDefaultStats(type);
}

Enemy::~Enemy() {}

void Enemy::update(float deltaTime)
{
    if (knockBackTimer > 0.0f)
    {
        knockBackTimer -= deltaTime;

        rawPosX += knockDirX * knockBackSpeed * deltaTime;
        rawPosY += knockDirY * knockBackSpeed * deltaTime;

        position.x = static_cast<int>(std::round(rawPosX));
        position.y = static_cast<int>(std::round(rawPosY));

        if (knockBackTimer <= 0.0f)
        {
            knockBackTimer = 0.0f;
            if (state == StateMachine::KNOCK_BACK)
                setState(StateMachine::IDLE);
        }
    }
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
        if (state == StateMachine::ATTACKING)
        {
            state = StateMachine::IDLE;
        }
    }
}


void Enemy::spawn(EnemyType _type, const SDL_Rect &_position, AnyFlag _flag, 
                  uint8_t _puzzleId)
{
    type = _type;
    position = _position;
    rawPosX = static_cast<float>(position.x);
    rawPosY = static_cast<float>(position.y);
    flag = _flag;
    puzzleId = _puzzleId;

    setDefaultStats(type);
}

void Enemy::move(float dirX, float dirY, float deltaTime)
{
    if (state == StateMachine::KNOCK_BACK ||
        state == StateMachine::DEFEATED) return;

    if (state != StateMachine::FOLLOWING)
    {
        movementTimer += deltaTime;
        if (movementTimer >= idleTime && state == StateMachine::IDLE)
        {
            movementTimer = 0.0f;
            // Select random direction
            int dir = std::rand() % 4;

            switch (dir)
            {
            case 0:
                wanderDirX = 1.0f;
                wanderDirY = 0.0f;
                break;
            case 1:
                wanderDirX = -1.0f;
                wanderDirY = 0.0f;
                break;
            case 2:
                wanderDirX = 0.0f;
                wanderDirY = 1.0f;
                break;
            case 3:
                wanderDirX = 0.0f;
                wanderDirY = -1.0f;
                break;
            }
            setState(StateMachine::WALKING);
        }
        else if (movementTimer >= movingTime && state == StateMachine::WALKING)
        {
            movementTimer = 0.0f;
            setState(StateMachine::IDLE);
            wanderDirX = 0.0f;
            wanderDirY = 0.0f;
            return;
        }

        dirX = wanderDirX;
        dirY = wanderDirY;
    }

    if (state == StateMachine::IDLE) return;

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

    if (std::abs(dirX) >= std::abs(dirY))
    {
        if (dirX > 0.0f)
        {
            direction = Direction::RIGHT;
        }
        else if (dirX < 0.0f)
        {
            direction = Direction::LEFT;
        }
    }
    else
    {
        if (dirY > 0.0f)
        {
            direction = Direction::FRONT;
        }
        else if (dirY < 0.0f)
        {
            direction = Direction::BACK;
        }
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

const SDL_Rect Enemy::getSpritePos() const
{
    SDL_Rect pos = {0, 0, 0, 0};
    int frames = 1;

    if (state == StateMachine::WALKING ||
        state == StateMachine::FOLLOWING)
    {
        pos = ENEMY_WALK;
        frames = WALK_FRAMES;
    }
    else if (state == StateMachine::IDLE)
    {
        pos = ENEMY_GUARD;
        frames = GUARD_FRAMES;
    }
    else if (state == StateMachine::DEFEATED || 
             state == StateMachine::KNOCK_BACK)
    {
        pos = ENEMY_DEFEAT;
        frames = DEFEAT_FRAMES;
    }
    else if (state == StateMachine::ATTACKING)
    {
        pos = ENEMY_ATTACK;
        frames = ATTACK_FRAMES;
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

const SDL_Rect *Enemy::getShadowPos() const
{
    return &ENEMY_SHADOW;
}

const SDL_Rect *Enemy::getPosition() const
{
    return &position;
}

const SDL_Rect *Enemy::getMapCollider() const
{
    return &collision;
}

const SDL_Rect *Enemy::getHurtBox() const
{
    return &hurtBox;
}

const SDL_Rect *Enemy::getHitBox() const
{
    return &hitBox;
}

int Enemy::getFollowingRadius() const
{
    return followingRadius;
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

float Enemy::getAnimationRate() const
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

ItemType Enemy::getDrop() const
{
    return drop;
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
    if (state == newState) return;
    
    if (state == StateMachine::KNOCK_BACK && knockBackTimer > 0.0f &&
        newState != StateMachine::DEFEATED)
    {
        return;
    }

    if (isAttacking() && newState != StateMachine::DEFEATED &&
        newState != StateMachine::KNOCK_BACK)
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

void Enemy::setActive(bool _active)
{
    active = _active;
}

bool Enemy::takeDamage(int amount)
{
    health -= amount;
    if (health <= 0)
    {
        health = 0;
        setState(StateMachine::DEFEATED);
        return true;
    }

    return false;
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
    speed = 30;
    health = 4;
    maxHealth = 4;
    attackDamage = 1;
    defense = 0;
    attackReach = 8;
    attackThickness = 16;
    currentAtlas = "assets/characters/slimeAtlas.png";
    spritePos = { 0, 0, 16, 16 };

    SPRITE_SIZE = 16;

    ENEMY_GUARD = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
    ENEMY_WALK = { 0, 32, SPRITE_SIZE, SPRITE_SIZE };
    ENEMY_PRE_ATTACK = { 64, 0, SPRITE_SIZE, SPRITE_SIZE };
    ENEMY_ATTACK = { 0, 64, SPRITE_SIZE, SPRITE_SIZE };
    ENEMY_DEFEAT = { 0, 48, SPRITE_SIZE, SPRITE_SIZE };

    GUARD_FRAMES = 4;
    WALK_FRAMES = 4;
    PRE_ATTACK_FRAMES = 4;
    ATTACK_FRAMES = 4;
    DEFEAT_FRAMES = 6;
    KNOCK_BACK_FRAMES = 2;

    drop = ItemType::DROP;

    switch (type)
    {
    case SLIME:
        speed = 30;
        health = 12;
        maxHealth = 12;
        ENEMY_GUARD = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
        ENEMY_WALK = { 0, 16, SPRITE_SIZE, SPRITE_SIZE };
        ENEMY_DEFEAT = { 0, 32, SPRITE_SIZE, SPRITE_SIZE };
        DEFEAT_FRAMES = 5;
        break;
    case SKELLY:
      break;
    }
}

void Enemy::setPositionX(int _x)
{
    position.x = _x;
    rawPosX = static_cast<float>(_x);
}

void Enemy::setPositionY(int _y)
{
    position.y = _y;
    rawPosY = static_cast<float>(_y);
}
