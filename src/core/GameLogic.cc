#include "GameLogic.h"
#include "ClayPot.h"
#include "Enemy.h"
#include "GameFlags.h"
#include "../GlobalEnums.h"
#include "Item.h"
#include "Player.h"
#include "SaveManager.h"
#include "Trigger.h"
#include <SDL2/SDL_rect.h>
#include <cstddef>
#include <variant>

#define castFlag(k) static_cast<std::size_t>(k)

GameLogic::GameLogic()
{
    running = true;
}

GameLogic::~GameLogic() {}

void GameLogic::init(int _scale, int _screenWidth, int _screenHeight, 
                     InputManager &_inputManager)
{
    scale = _scale;
    screenWidth  = _screenWidth;
    screenHeight = _screenHeight;
    input = &_inputManager;

    if (!SaveManager::load(saveData, saveFileSelected))
    {
        std::cout << "[GameLogic] No savefile found (" << saveFileSelected 
            << "). A new one will be created.\n";
        SaveManager::setDefault(saveData);
    }

    // TESTING
    saveData.objects.set(castFlag(ObjectFlag::HAS_SWORD));

    initPlayer();
    loadLevel(saveData.mapName);

    const MapData *currentMap = tilemap.getCurrentMap();
    camera.init(
        screenWidth,
        screenHeight,
        currentMap->mapWidth * currentMap->tileSize,
        currentMap->mapHeight * currentMap->tileSize
    );
}

void GameLogic::update(const float &_deltaTime)
{
    deltaTime = _deltaTime;

    if (mapChanged)
    {
        mapChanged = false;
        // Clear items
        for (auto &item : permanentItemPool) item.setPickable(false);
        for (auto &item : itemPool) item.setPickable(false);

        player.setPosition(nextSpawnPos);
        camera.centerCamera(nextSpawnPos.x, nextSpawnPos.y);

        loadLevel(nextMapName);

        const MapData *map = tilemap.getCurrentMap();
        camera.setMapBounds(map->mapWidth * map->tileSize,
                            map->mapHeight * map->tileSize);

        isPlayerReading = false;
        return;
    }

    checkTriggerCollisions();

    camera.update(*player.getPosition());

    player.update(deltaTime);

    updateEnemies();
    
    updateAnimations();

    if (checkKeyPressed("debug"))
    {
        debugMode = !debugMode;
        const SDL_Rect *pos = player.getPosition();
        std::cout << "[GameLogic] Player pos x: " << pos->x << " | y: " 
            << pos->y << " | Health: " << player.getHealth() << std::endl;
    }

    if (checkKeyPressed("revive") && !isPlayerReading)
    {
        player.heal(100);
        player.setState(StateMachine::IDLE);
        std::cout << "[GameLogic] Player revived!\n";
    }

    if (checkKeyPressed("saveFile"))
    {
        std::cout << "[GameLogic] File: " << saveFileSelected << " saved!\n";
        updateSavedData();
        SaveManager::save(saveData, saveFileSelected);
    }
    if (checkKeyPressed("deleteSaveFile"))
    {
        std::cout << "[GameLogic] File: " << saveFileSelected << " deleted!\n";
        SaveManager::deleteSave(saveFileSelected);
    }
}

void GameLogic::updateEnemies()
{
    for (Enemy &enemy : enemyPool)
    {
        if (!enemy.isActive()) continue;

        enemy.update(deltaTime);

        const SDL_Rect *enemyPos = enemy.getPosition();
        const SDL_Rect *playerPos = player.getPosition();

        int dX = playerPos->x - enemyPos->x;
        int dY = playerPos->y - enemyPos->y;

        dX *= dX;
        dY *= dY;

        int radius = enemy.getFollowingRadius();
        float dirX = 0.0f, dirY = 0.0f;
        if (dX + dY <= radius * radius)
        {
            enemy.setState(StateMachine::FOLLOWING);
            dirX = static_cast<float>(enemyPos->x - playerPos->x);
            dirY = static_cast<float>(enemyPos->y - playerPos->y);

            float length = std::sqrt(dirX * dirX + dirY * dirY);
            if (length > 0.0001f)
            {
                dirX /= -length;
                dirY /= -length;
            }
            else
            {
                dirX = 0.0f;
                dirY = 1.0f;
            }
        }
        else
        {
            if (enemy.getState() == StateMachine::FOLLOWING)
            {
                enemy.setState(StateMachine::IDLE);
            }
        }

        enemy.move(dirX, dirY, deltaTime);

        const SDL_Rect *colliderOffset = enemy.getMapCollider();

        SDL_Rect colX = {
            enemyPos->x + colliderOffset->x,
            enemyPos->y + colliderOffset->y,
            colliderOffset->w,
            colliderOffset->h
        };

        if (physics.checkMapCollisions(colX, *tilemap.getCurrentMap(), Axis::X))
        {
            enemy.setPositionX(colX.x - colliderOffset->x);
        }

        enemyPos = enemy.getPosition();
        SDL_Rect colY = {
            enemyPos->x + colliderOffset->x,
            enemyPos->y + colliderOffset->y,
            colliderOffset->w,
            colliderOffset->h
        };

        if (physics.checkMapCollisions(colY, *tilemap.getCurrentMap(), Axis::Y))
        {
            enemy.setPositionY(colY.y - colliderOffset->y);
        }
    }
}

void GameLogic::updateAnimations()
{
    bgTimer += deltaTime;
    playerTimer += deltaTime;
    enemyTimer += deltaTime;

    if (bgTimer >= bgRateAnimation)
    {
        bgTimer = 0.0f;
        tilemap.updateSprites();
    }

    float rate = player.getAnimationRate();
    if (playerTimer >= rate)
    {
        playerTimer = 0.0f;
        player.updateSprite();
    }

    rate = enemyPool[0].getAnimationRate();
    if (enemyTimer >= rate)
    {
        enemyTimer = 0.0f;
        for (Enemy &enemy : enemyPool)
        {
            if (!enemy.isActive()) continue;
            enemy.updateSprite();
        }
    }

    // Permanent Items
    for (Item &item : permanentItemPool)
    {
        if(!item.isPickable()) continue;
        item.updateItem(deltaTime);
    }

    // Temporal Items
    for (Item &item : itemPool)
    {
        if(!item.isPickable()) continue;
        item.updateItem(deltaTime);
    }

    for (ClayPot &pot : clayPotPool)
    {
        if (pot.isActive()) pot.update(deltaTime);
    }
}

void GameLogic::loadLevel(const std::string &levelName)
{
    tilemap.loadTileMap(levelName);

    const MapData *map = tilemap.getCurrentMap();

    triggers.clear();
    triggerGrid.clear();
    triggerGrid.resize(map->mapWidth * map->mapHeight);

    size_t bushCount = 0;
    for (int tile : map->decorationMap)
    {
        if (tile == BUSH_TILE)
        {
            // 2 triggers per bush
            bushCount += 2;
        }
    }

    size_t objMapSize = map->objectMap.size();
    triggers.reserve(objMapSize + bushCount);
    potIdx = 0;
    for (size_t i = 0; i < objMapSize; ++i)
    {
        const AnyFlag &flag = map->objectMap[i].trigger.flag;
        if (map->objectMap[i].isItem)
        {
            addPermanentItem(
                map->objectMap[i].trigger.itemType,
                map->objectMap[i].position,
                SourceItem::GROUND_ITEM,
                flag
            );
            continue;
        }

        bool test = false;
        if (auto *f = std::get_if<ChestFlag>(&flag))
        {
            test = saveData.chests.test(castFlag(*f));
        }
        else if (auto *f = std::get_if<ObjectFlag>(&flag))
        {
            test = saveData.objects.test(castFlag(*f));
        }
        else if (auto *f = std::get_if<MissionFlag>(&flag))
        {
            test = saveData.missions.test(castFlag(*f));
        }
        else if (auto *f = std::get_if<DoorFlag>(&flag))
        {
            test = saveData.doors.test(castFlag(*f));
        }

        if (test) continue;

        if (map->objectMap[i].tileId == CLAY_POT_TILE)
        {            
            clayPotPool[potIdx].init(map->objectMap[i].position, 
                                     WORLD_ATLAS_WIDTH, map->tileSize);
        }

        triggers.push_back(createTriggerFromData(map->objectMap[i], i));
    }

    int size = map->decorationMap.size();
    for (int i = 0; i < size; ++i)
    {
        int width = map->mapWidth;
        int tileSize = map->tileSize;
        if (map->decorationMap[i] == BUSH_TILE)
        {
            triggers.push_back(createBushTrigger(i, width,
                                                    tileSize, true));
            triggers.push_back(createBushTrigger(i, width,
                                                    tileSize, false));
        }
    }

    for (auto &trigger : triggers)
    {
        registerTriggerInGrid(&trigger);
    }

    enemyPoolIdx = 0;
    for (const EnemyData &data : map->enemyMap)
    {
        enemyPool[enemyPoolIdx].spawn(
            data.type,
            data.position,
            data.flag,
            data.puzzleId
        );

        ++enemyPoolIdx;
    }

    size = enemyPool.size();
    for (int i = enemyPoolIdx; i < size; ++i)
    {
        enemyPool[i].setActive(false);
    }
}

const Player *GameLogic::getPlayer()
{
    return &player;
}

const Tilemap *GameLogic::getTileMap()
{
    return &tilemap;
}

const Camera *GameLogic::getCamera()
{
    return &camera;
}

const std::vector<TriggerZone> *GameLogic::getObjectMap() const
{
    return &triggers;
}

const std::string GameLogic::getCurrentText() const
{
    return currentText;
}

const std::string GameLogic::getDialogueBoxName() const
{
    return dialogueBox;
}

const std::array<Item, 256> *GameLogic::getItemPool() const
{
    return &itemPool;
}

const std::array<Item, 128> *GameLogic::getPermItemPool() const
{
    return &permanentItemPool;
}

const std::array<ClayPot, 32> *GameLogic::getClayPotPool() const
{
    return &clayPotPool;
}

const std::array<Enemy, 32> *GameLogic::getEnemyPool() const
{
    return &enemyPool;
}

int GameLogic::getKeyItemPos() const
{
    return holdItemIdx;
}

bool GameLogic::isRunning() const
{
    return running;
}

bool GameLogic::isInDebugMode() const
{
    return debugMode;
}

bool GameLogic::textBoxVisible() const
{
    return textBoxVisibility;
}

void GameLogic::setRunning(bool value)
{
    running = value;
}

void GameLogic::handlePlayerMovement(float dirX, float dirY)
{
    // No movement neither direction change while defeated
    if (player.getState() == StateMachine::DEFEATED || isPlayerReading)
    {
        return;
    }

    if (player.getState() != StateMachine::KNOCK_BACK)
    {
        // Normalize
        if (dirX != 0.0f && dirY != 0.0f)
        {
            dirX *= 0.7071f;
            dirY *= 0.7071f;
        }

        if (dirX == 0.0f && dirY == 0.0f)
        {
            player.move(0.0f, 0.0f, deltaTime);
            player.setState(StateMachine::IDLE);
            return;
        }

        if (player.isAttacking())
        {
            player.move(0.0f, 0.0f, deltaTime);
            return;
        }

        player.setState(StateMachine::WALKING);

        Direction currentDir = player.getDirection();

        bool keepingDir = (currentDir == Direction::RIGHT && dirX > 0.0f) ||
                          (currentDir == Direction::LEFT  && dirX < 0.0f) ||
                          (currentDir == Direction::FRONT && dirY > 0.0f) ||
                          (currentDir == Direction::BACK  && dirY < 0.0f);

        if (!keepingDir)
        {
            if (dirX > 0.0f)
                player.setDirection(Direction::RIGHT);
            else if (dirX < 0.0f)
                player.setDirection(Direction::LEFT);
            else if (dirY > 0.0f)
                player.setDirection(Direction::FRONT);
            else if (dirY < 0.0f)
                player.setDirection(Direction::BACK);
        }

        player.move(dirX, dirY, deltaTime);
    }
    
    const SDL_Rect *colliderOffset = player.getCollision();
    const SDL_Rect *playerPos = player.getPosition();

    SDL_Rect colX = {
        playerPos->x + colliderOffset->x,
        playerPos->y + colliderOffset->y,
        colliderOffset->w,
        colliderOffset->h
    };

    if (physics.checkMapCollisions(colX, *tilemap.getCurrentMap(), Axis::X))
    {
        player.setPositionX(colX.x - colliderOffset->x);
    }

    playerPos = player.getPosition();
    SDL_Rect colY = {
        playerPos->x + colliderOffset->x,
        playerPos->y + colliderOffset->y,
        colliderOffset->w,
        colliderOffset->h
    };

    if (physics.checkMapCollisions(colY, *tilemap.getCurrentMap(), Axis::Y))
    {
        player.setPositionY(colY.y - colliderOffset->y);
    }
}

void GameLogic::initPlayer()
{
    player.init(saveData.position, {3, 10, 10, 5}, saveData);
}

void GameLogic::registerTriggerInGrid(TriggerZone *trigger)
{
    const SDL_Rect *area = trigger->getArea();
    const SDL_Rect *pos  = trigger->getPosition();

    const int tileSize = tilemap.getCurrentMap()->tileSize;
    const int mapWidth  = tilemap.getCurrentMap()->mapWidth;
    const int mapHeight = tilemap.getCurrentMap()->mapHeight;

    int worldX = pos->x + area->x;
    int worldY = pos->y + area->y;

    int startX = std::max(0, worldX / tileSize);
    int startY = std::max(0, worldY / tileSize);
    int endX   = std::min(mapWidth - 1,  (worldX + area->w - 1) / tileSize);
    int endY   = std::min(mapHeight - 1, (worldY + area->h - 1) / tileSize);

    for (int y = startY; y <= endY; ++y) 
    {
        for (int x = startX; x <= endX; ++x) 
        {
            int index = y * mapWidth + x;
            triggerGrid[index].push_back(trigger);
        }
    }
}

void GameLogic::checkTriggerCollisions()
{
    const SDL_Rect *colOffset = player.getCollision();
    const SDL_Rect *playerPos = player.getPosition();

    SDL_Rect playerWorldHitbox = {
        playerPos->x + colOffset->x,
        playerPos->y + colOffset->y,
        colOffset->w,
        colOffset->h
    };

    const int tileSize  = tilemap.getCurrentMap()->tileSize;
    const int mapWidth  = tilemap.getCurrentMap()->mapWidth;
    const int mapHeight = tilemap.getCurrentMap()->mapHeight;

    int startX = std::max(0, playerWorldHitbox.x / tileSize);
    int startY = std::max(0, playerWorldHitbox.y / tileSize);
    int endX = std::min(mapWidth - 1, 
                        (playerWorldHitbox.x + playerWorldHitbox.w - 1) / tileSize);
    int endY = std::min(mapHeight - 1, 
                        (playerWorldHitbox.y + playerWorldHitbox.h - 1) / tileSize);

    bool actionPressed = checkKeyPressed("action");
    if (actionPressed && isPlayerReading &&
        player.getState() == StateMachine::ITEM_HOLD)
    {
        showMessage("");
    }

    std::unordered_set<TriggerZone*> checkedTriggers;

    for (int y = startY; y <= endY; ++y) 
    {
        for (int x = startX; x <= endX; ++x) 
        {
            int index = y * mapWidth + x;

            for (TriggerZone *trigger : triggerGrid[index])
            {
                if (checkedTriggers.insert(trigger).second) 
                {
                    trigger->checkCollisions(playerWorldHitbox, actionPressed, 
                                             false);
                }

                if (mapChanged) // Avoid searching in empty data structures
                {
                    return;
                }
            }
        }
    }

    // Check permanent items
    for (Item &item : permanentItemPool)
    {
        if (!item.isPickable()) continue;

        const SDL_Rect *itemPos = item.getPosition();
        const SDL_Rect *itemCol = item.getCollider();
        SDL_Rect itemWorldCol = {
            itemCol->x + itemPos->x,
            itemCol->y + itemPos->y,
            itemCol->w,
            itemCol->h
        };

        if (SDL_HasIntersection(&playerWorldHitbox, &itemWorldCol))
        {
            if (item.isKeyItem())
            {
                // Set fake item to hold
                itemPool[holdItemIdx].spawn(
                    item.getType(),
                    { -16, -16, 0, 0 },
                    SourceItem::CHEST_ITEM,
                    std::monostate{}
                );
                player.setState(StateMachine::ITEM_HOLD);
                showMessage(*item.getMsg());
            }
            updateStats(item.getType());
            item.setPickable(false);
            AnyFlag flag = item.getFlag();
            if (auto *f = std::get_if<ObjectFlag>(&flag))
            {
                saveData.objects.set(castFlag(*f));
            }
        }
    }

    // Check temporal items
    for (Item &item : itemPool)
    {
        if (!item.isPickable()) continue;

        const SDL_Rect *itemPos = item.getPosition();
        const SDL_Rect *itemCol = item.getCollider();
        SDL_Rect itemWorldCol = {
            itemCol->x + itemPos->x,
            itemCol->y + itemPos->y,
            itemCol->w,
            itemCol->h
        };

        if (SDL_HasIntersection(&playerWorldHitbox, &itemWorldCol))
        {
            if (item.isKeyItem())
            {
                // Set fake item to hold
                itemPool[holdItemIdx].spawn(
                    item.getType(),
                    { -16, -16, 0, 0 },
                    SourceItem::CHEST_ITEM,
                    std::monostate{}
                );
                player.setState(StateMachine::ITEM_HOLD);
                showMessage(*item.getMsg());
            }
            updateStats(item.getType());
            item.setPickable(false);
            AnyFlag flag = item.getFlag();
            if (auto *f = std::get_if<ObjectFlag>(&flag))
            {
                saveData.objects.set(castFlag(*f));
            }
        }
    }

    if (checkKeyPressed("attack") && !isPlayerReading &&
        saveData.objects.test(castFlag(ObjectFlag::HAS_SWORD)))
    {
        if (!player.isAttacking())
        {
            attackedEnemies.clear();
            player.setState(StateMachine::ATTACKING);
        }
    }

    if (player.isAttacking())
    {
        const SDL_Rect swordHitbox = player.getSwordHitbox();

        SDL_Rect swordWorldHitbox = {
            playerPos->x + swordHitbox.x,
            playerPos->y + swordHitbox.y,
            swordHitbox.w,
            swordHitbox.h
        };

        int sStartX = std::max(0, swordWorldHitbox.x / tileSize);
        int sStartY = std::max(0, swordWorldHitbox.y / tileSize);
        int sEndX   = std::min(mapWidth - 1, 
                               (swordWorldHitbox.x + swordWorldHitbox.w - 1) / tileSize);
        int sEndY   = std::min(mapHeight - 1, 
                               (swordWorldHitbox.y + swordWorldHitbox.h - 1) / tileSize);

        std::unordered_set<TriggerZone*> checkedAttackTriggers;

        for (int y = sStartY; y <= sEndY; ++y)
        {
            for (int x = sStartX; x <= sEndX; ++x)
            {
                int index = y * mapWidth + x;
                for (TriggerZone *trigger : triggerGrid[index])
                {
                    if (checkedAttackTriggers.insert(trigger).second)
                    {
                        trigger->checkCollisions(swordWorldHitbox, false, true);
                    }
                }
            }
        }

        for (Enemy &enemy : enemyPool)
        {
            if (!enemy.isActive() || !enemy.isAlive()) continue;

            const SDL_Rect *enemyPos = enemy.getPosition();
            const SDL_Rect *hurtBox  = enemy.getHurtBox();

            SDL_Rect enemyWorldHurtBox = {
                enemyPos->x + hurtBox->x,
                enemyPos->y + hurtBox->y,
                hurtBox->w,
                hurtBox->h
            };

            if (SDL_HasIntersection(&enemyWorldHurtBox, &swordWorldHitbox) &&
                attackedEnemies.insert(&enemy).second)
            {
                enemy.knockBack(playerPos->x, playerPos->y);
                if (enemy.takeDamage(player.getAttackDmg()))
                {
                    addTemporalItem(
                        enemy.getDrop(),
                        *enemy.getPosition(),
                        SourceItem::GROUND_ITEM,
                        std::monostate{}
                    );
                }
            }
        }
    }

    // Check enemies
    for (Enemy &enemy : enemyPool)
    {
        if (!enemy.isActive() || !enemy.isAlive()) continue;
        
        const SDL_Rect *enemyPos = enemy.getPosition();
        const SDL_Rect *enemyCol = enemy.getHitBox();
        SDL_Rect enemyWorldCol = {
            enemyCol->x + enemyPos->x,
            enemyCol->y + enemyPos->y,
            enemyCol->w,
            enemyCol->h
        };

        if (SDL_HasIntersection(&playerWorldHitbox, &enemyWorldCol))
        {
            this->player.knockBack(
                enemy.getPosition()->x,
                enemy.getPosition()->y
            );
            this->player.takeDamage(enemy.getAttackDmg(), true);
        }
    }
}

bool GameLogic::checkKeyPressed(const std::string &action)
{
    bool isPressed = false;

    if (action == "action" && input->isKeyPressed(SDL_SCANCODE_E))
    {
        isPressed = true;
    }
    else if (action == "attack" && input->isKeyPressed(SDL_SCANCODE_SPACE))
    {
        isPressed = true;
    }
    else if (action == "debug" && input->isKeyPressed(SDL_SCANCODE_F3))
    {
        isPressed = true;
    }
    else if (action == "revive" && input->isKeyPressed(SDL_SCANCODE_1))
    {
        isPressed = true;
    }
    else if (action == "saveFile" && input->isKeyPressed(SDL_SCANCODE_2))
    {
        isPressed = true;
    }
    else if (action == "deleteSaveFile" && input->isKeyPressed(SDL_SCANCODE_3))
    {
        isPressed = true;
    }

    return isPressed;
}

TriggerZone GameLogic::createTriggerFromData(const ObjectData &data, size_t i)
{
    TriggerCallback action = nullptr;

    switch (data.trigger.event)
    {
        case TriggerEvent::CHANGE_MAP:
            action = [this, data](TriggerZone *self) {
                nextSpawnPos = *self->getSpawnPos();
                nextMapName = data.trigger.map;
                mapChanged = true;
            };
            break;
        case TriggerEvent::MSG_SIGN:
            action = [this, data](TriggerZone*) {
                dialogueBox = SIGN_BOX;
                showMessage(data.trigger.msg);
            };
            break;
        case TriggerEvent::MSG_SIGN_MOSS:
            action = [this, data](TriggerZone*) {
                dialogueBox = SIGN_MOSS_BOX;
                showMessage(data.trigger.msg);
            };
            break;
        case TriggerEvent::MSG_SIGN_WOOD:
            action = [this, data](TriggerZone*) {
                dialogueBox = SIGN_WOOD_BOX;
                showMessage(data.trigger.msg);
            };
            break;
        case TriggerEvent::MSG_SIGN_WOOD_MOSS:
            action = [this, data](TriggerZone*) {
                dialogueBox = SIGN_WOOD_MOSS_BOX;
                showMessage(data.trigger.msg);
            };
            break;
        case TriggerEvent::MSG_NPC:
            action = [this, data](TriggerZone*) {
                dialogueBox = ELEGANT_BOX;
                showMessage(data.trigger.msg);
            };
            break;
        case TriggerEvent::TAKE_DMG:
            action = [this, data](TriggerZone*) {
                showConsoleMessage(data.trigger.msg);
                this->player.knockBack(
                    data.position.x,
                    data.position.y
                );
                this->player.takeDamage(data.trigger.amount, false);
            };
            break;
        case TriggerEvent::HEAL:
            action = [this, data](TriggerZone*) {
                this->player.heal(data.trigger.amount);
                showConsoleMessage(data.trigger.msg);
            };
            break;
        case TriggerEvent::CHEST:
            action = [this, data, i](TriggerZone*) {
                dialogueBox = ELEGANT_BOX;
                this->addTemporalItem(data.trigger.itemType, data.position,
                                      SourceItem::CHEST_ITEM, std::monostate{});
                // Change sprite to opened chest
                triggers[i].setTileId(data.tileId + 1);
                setFlag(data.trigger.flag);
            };
            break;
        case TriggerEvent::CLAY_POT:
            action = [this, data, idx = potIdx++](TriggerZone *) {
                // Break pot
                clayPotPool[idx].startBreakAnim();
                // Drop item
                this->addTemporalItem(data.trigger.itemType, data.position, 
                                SourceItem::GROUND_ITEM, std::monostate {});
            };
            break;
        case TriggerEvent::NONE:
        default:
            action = nullptr;
            break;
    }

    return TriggerZone(
        data.tileId,
        data.position,
        data.enabled,
        data.trigger.area,
        data.trigger.spawnPos,
        action,
        data.trigger.type,
        data.trigger.oneShot,
        data.trigger.isActive
    );
}

TriggerZone GameLogic::createBushTrigger(int i, int width, int tileSize,
                                         bool oneShot)
{
    int x = (i % width) * tileSize;
    int y = (i / width) * tileSize;

    TriggerType type = TriggerType::ON_ENTER;
    TriggerCallback action = nullptr;
    if (oneShot)
    {
        type = TriggerType::ON_ATTACK;
        //action = []() {
        //    drawParticle(...);
        //};
        action = [this, i](TriggerZone *self) {
            if (MapData *map = this->tilemap.getCurrentMapMutable())
            {
                map->decorationMap[i] = BUSH_TILE + 1;
            }
            self->setTileId(self->getTileId() + 1);
            // Drop item
        };
    }
    else
    {
        action = [this](TriggerZone*) {
            showConsoleMessage("Bush particle!");
        };
    }

    return TriggerZone(
        BUSH_TILE,
        { // Position
            x,
            y,
            tileSize,
            tileSize
        },
        true,
        { // Area
            0,
            0,
            tileSize,
            tileSize
        },
        { 0, 0, 0, 0 }, // Spawn Pos
        action,
        type,
        oneShot,
        true
    );
}

void GameLogic::showMessage(const std::string &msg)
{
    if (!textBoxVisibility)
    {
        isPlayerReading = true;
        currentText = msg;
        textBoxVisibility = true;
    }
    else
    {
        isPlayerReading = false;
        textBoxVisibility = false;
        currentText = "If this shows, its an error.";
    }
}

void GameLogic::showConsoleMessage(const std::string &msg) const
{
    std::cout << msg << std::endl;
}

void GameLogic::updateStats(ItemType type)
{
    switch (type)
    {
        case HEART:
            player.heal(4);
            break;
        case HEART_CONTAINER:
            player.addHeart();
            break;
        case HEART_PIECE:
            player.addHeart(); // TODO: add heart piece system
            break;
        case RUPEE:
            player.addRupee(1);
            break;
        case RUPEE_PINK:
            player.addRupee(5);
            break;
        case SWORD:
            break;
        case JAM:
            break;
        case DROP:
          break;
        }
}

void GameLogic::addTemporalItem(ItemType type, const SDL_Rect &pos,
                                SourceItem src, AnyFlag flag)
{
    SDL_Rect col = { 0, 4, 16, 16 };
    ItemType itemType = type;
    if (type == ItemType::DROP)
    {
        if (player.getHealth() < player.getMaxHealth())
        {
            itemType = ItemType::HEART;
        }
        else itemType = ItemType::RUPEE;
    }

    for (Item &item : itemPool)
    {
        if (!item.isPickable())
        {
            item.spawn(itemType, pos, src, flag);
            item.setCollision(&col);
            return;
        }
    }

    itemPool[itemPoolIdx].spawn(itemType, pos, src, flag);
    itemPool[itemPoolIdx++].setCollision(&col);
}

void GameLogic::addPermanentItem(ItemType type, const SDL_Rect &pos,
                                 SourceItem src, AnyFlag flag)
{
    SDL_Rect col = { 0, 4, 16, 16 };
    ItemType itemType = type;
    if (type == ItemType::DROP)
    {
        if (player.getHealth() < player.getMaxHealth())
        {
            itemType = ItemType::HEART;
        }
        else itemType = ItemType::RUPEE;
    }

    for (Item &item : permanentItemPool)
    {
        if (!item.isPickable())
        {
            item.spawn(itemType, pos, src, flag);
            item.setCollision(&col);
            return;
        }
    }

    permanentItemPool[permanentItemPoolIdx].spawn(itemType, pos, src, flag);
    permanentItemPool[permanentItemPoolIdx++].setCollision(&col);

    if (permanentItemPoolIdx >= 128) permanentItemPoolIdx = 0;
}

void GameLogic::addEnemy(EnemyType type, const SDL_Rect &pos, AnyFlag flag,
                         uint8_t puzzleId)
{
    EnemyType enemyType = type;

    for (Enemy &enemy : enemyPool)
    {
        if (!enemy.isAlive())
        {
            enemy.spawn(enemyType, pos, flag, puzzleId);
            return;
        }
    }

    enemyPool[enemyPoolIdx++].spawn(enemyType, pos, flag, puzzleId);

    if (enemyPoolIdx >= 16) enemyPoolIdx = 0;
}

void GameLogic::updateSavedData()
{
    saveData.mapName = tilemap.getCurrentMap()->name;
    player.updateData(saveData);
}

void GameLogic::setFlag(const AnyFlag &_flag)
{
    const AnyFlag &flag = _flag;
    if (auto *f = std::get_if<ChestFlag>(&flag))
    {
        saveData.chests.set(castFlag(*f));
    }
    else if (auto *f = std::get_if<ObjectFlag>(&flag))
    {
        saveData.objects.set(castFlag(*f));
    }
    else if (auto *f = std::get_if<MissionFlag>(&flag))
    {
        saveData.missions.set(castFlag(*f));
    }
    else if (auto *f = std::get_if<DoorFlag>(&flag))
    {
        saveData.doors.set(castFlag(*f));
    }
}
