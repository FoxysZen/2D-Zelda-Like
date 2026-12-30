#include "RenderEngine.h"
#include "LevelManager.h"
#include "TileIds.h"
#include "UiManager.h"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <cstdint>
#include <string>

RenderEngine::RenderEngine(int width, int height) : ui(width, height)
{
    screenWidth  = width;
    screenHeight = height;
}

RenderEngine::~RenderEngine() {}

int RenderEngine::init(const char *title, int _scale)
{
    scale = _scale;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "Error initializing SDL2: " << SDL_GetError() << std::endl;
        return 1;
    }

    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screenWidth * scale,
        screenHeight * scale,
        SDL_WINDOW_SHOWN
    );
    if (!window)
    {
        std::cerr << "Error creating window: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Surface* icon = IMG_Load("assets/icon.png");
    if (icon != nullptr) 
    {
        SDL_SetWindowIcon(window, icon);
        SDL_FreeSurface(icon);
    } 
    else 
    {
        std::cerr << "Warning: Could not load window icon: " << IMG_GetError()
            << std::endl;
    }

    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer)
    {
        std::cerr << "Error creating renderer: " << SDL_GetError() << std::endl;
        return 1;
    }

    font.init(renderer);

    // Load textures
    loadTexture(ELEGANT_BOX);
    loadTexture(SIGN_BOX);
    loadTexture(SIGN_MOSS_BOX);
    loadTexture(SIGN_WOOD_BOX);
    loadTexture(SIGN_WOOD_MOSS_BOX);
    loadTexture(ITEM_ATLAS);
    loadTexture(SLIME_ATLAS);
    loadTexture(UI_ATLAS);

    return 0;
}

void RenderEngine::quit()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int RenderEngine::loadTexture(const std::string &texture)
{
    SDL_Texture* atlas = IMG_LoadTexture(renderer, texture.c_str());
    if (!atlas)
    {
        std::cerr << "Error loading texture '" << texture << "': " 
            << SDL_GetError() << std::endl;
        return -1;
    }
    atlases[texture] = atlas;

    return 0;
}

void RenderEngine::render(GameLogic *game)
{
    // BG color fill
    SDL_SetRenderDrawColor(renderer, 155, 188, 15, 255);
    SDL_RenderClear(renderer);

    const MapData *map = game->getTileMap()->getCurrentMap();
    const int mapWidth = map->mapWidth;
    const int mapHeight = map->mapHeight;
    const int tileSize = map->tileSize;
    const std::string mapAtlas = map->atlas;
    setMapAtlas(mapAtlas);

    // Camera Bounds for Tile Culling
    SDL_Rect viewPort = game->getCamera()->getViewPort();
    int startX = viewPort.x / tileSize;
    int startY = viewPort.y / tileSize;
    int endX   = (viewPort.x + viewPort.w) / tileSize + 2;
    int endY   = (viewPort.y + viewPort.h) / tileSize + 2;

    startX = std::max(0, startX);
    startY = std::max(0, startY);
    endX   = std::min(mapWidth, endX);
    endY   = std::min(mapHeight, endY);

    int atlasWidth;
    SDL_QueryTexture(
        atlases[mapAtlas],
        nullptr,
        nullptr,
        &atlasWidth,
        nullptr
    );
    const int tilesPerRow = atlasWidth / tileSize;

    // Map
    for (int y = startY; y < endY; ++y)
    {
        for (int x = startX; x < endX; ++x)
        {
            // Base Tiles
            uint16_t tileId = map->worldMap[y * mapWidth + x];

            int animate = hasAnimation(tileId);

            int animationFrame = 
                game->getTileMap()->getAnimationFrameIndex(is2FrameAnimation(tileId));
            
            // Tile position in the PNG
            int i = (tileId + animationFrame * animate) % tilesPerRow * tileSize;
            int j = (tileId + animationFrame * animate) / tilesPerRow * tileSize;
            SDL_Rect tileTexture = {i, j, tileSize, tileSize};

            // Tile position in the world space.
            int posX = x * tileSize;
            int posY = y * tileSize;
            SDL_Rect tilePos = {
                (posX - viewPort.x) * scale,
                (posY - viewPort.y) * scale,
                tileSize * scale,
                tileSize * scale
            };

            SDL_RenderCopy(renderer, atlases[mapAtlas], &tileTexture, &tilePos);

            // Decoration Tiles
            tileId = map->decorationMap[y * mapWidth + x];
            animate = hasAnimation(tileId);
            animationFrame = 
                game->getTileMap()->getAnimationFrameIndex(is2FrameAnimation(tileId));
            
            if (tileId != 0)
            {                
                // Tile position in the PNG
                i = ((tileId + animationFrame * animate) % tilesPerRow) * tileSize;
                j = ((tileId + animationFrame * animate) / tilesPerRow) * tileSize;
                tileTexture  = {i, j, tileSize, tileSize};
                
                // Tile position in the world space can be reutilized.
                
                SDL_RenderCopy(renderer, atlases[mapAtlas], &tileTexture, &tilePos);
            }
        }
    }

    // Render Objects
    const std::vector<TriggerZone> *objectMap = game->getObjectMap();
    for (const auto &data : *objectMap)
    {
        if (!data.isEnabled() || data.getTileId() == 0) continue;
        
        uint16_t tileId = data.getTileId();
        if (tileId == BUSH_TILE || tileId == BUSH_TILE + 1 || 
            tileId == CLAY_POT_TILE) continue;
        
        int animate = hasAnimation(tileId);

        int animationFrame = 
            game->getTileMap()->getAnimationFrameIndex(is2FrameAnimation(tileId));

        // Tile position in the PNG
        SDL_Rect tileTexture = {
            (tileId + animationFrame * animate) % tilesPerRow * tileSize,
            (tileId + animationFrame * animate) / tilesPerRow * tileSize,
            16,
            16
        };

        // Tile position in the world space.
        const SDL_Rect *position = data.getPosition();
        SDL_Rect tilePos = {
            (position->x - viewPort.x) * scale,
            (position->y - viewPort.y) * scale,
            position->w * scale,
            position->h * scale
        };

        // TODO: change the atlas to the objetAtlas
        SDL_RenderCopy(renderer, atlases[mapAtlas], &tileTexture, &tilePos);
    }

    // Permanent Items
    const std::array<Item, 128> *permItemPool = game->getPermItemPool();
    for (const Item &item : *permItemPool)
    {
        if (!item.isPickable()) continue;

        SDL_Rect tileTexture = item.getSpritePos();
        
        const SDL_Rect *position = item.getPosition();
        int offset = item.getOffset();
        SDL_Rect tilePos = {
            (position->x - viewPort.x) * scale,
            (position->y + offset - viewPort.y) * scale,
            position->w * scale,
            position->h * scale
        };
        SDL_Rect shadowPos = {
            (position->x - viewPort.x) * scale,
            (position->y - viewPort.y) * scale,
            position->w * scale,
            position->h * scale
        };

        const SDL_Rect *shadow =
            (item.isBigShadow()) ? &BIG_SHADOW : &SMALL_SHADOW;
        
        SDL_RenderCopy(renderer, atlases[ITEM_ATLAS], shadow, &shadowPos);
        SDL_RenderCopy(renderer, atlases[ITEM_ATLAS], &tileTexture, &tilePos);
    }

    // Temporal Items
    const std::array<Item, 256> *itemPool = game->getItemPool();
    for (const Item &item : *itemPool)
    {
        if (!item.isPickable()) continue;

        SDL_Rect tileTexture = item.getSpritePos();
        
        const SDL_Rect *position = item.getPosition();
        int offset = item.getOffset();
        SDL_Rect tilePos = {
            (position->x - viewPort.x) * scale,
            (position->y + offset - viewPort.y) * scale,
            position->w * scale,
            position->h * scale
        };
        SDL_Rect shadowPos = {
            (position->x - viewPort.x) * scale,
            (position->y - viewPort.y) * scale,
            position->w * scale,
            position->h * scale
        };

        const SDL_Rect *shadow =
            (item.isBigShadow()) ? &BIG_SHADOW : &SMALL_SHADOW;
        
        SDL_RenderCopy(renderer, atlases[ITEM_ATLAS], shadow, &shadowPos);
        SDL_RenderCopy(renderer, atlases[ITEM_ATLAS], &tileTexture, &tilePos);
    }

    // Render Clay Pots
    const std::array<ClayPot, 32> *clayPotPool = game->getClayPotPool();
    for (const ClayPot &pot : *clayPotPool)
    {
        if (!pot.isActive()) continue;

        SDL_Rect spritePos = pot.getSpritePos();
        const SDL_Rect *position = pot.getPosition();
        SDL_Rect tilePos = {
            (position->x - viewPort.x) * scale,
            (position->y - viewPort.y) * scale,
            position->w * scale,
            position->h * scale
        };

        SDL_RenderCopy(renderer, atlases[mapAtlas], &spritePos, &tilePos);
    }

    // Render Enemies
    const auto &enemies = game->getEnemyPool();
    for (const Enemy &enemy : *enemies)
    {
        if (!enemy.isActive()) continue;

        const SDL_Rect *enemyPos = enemy.getPosition();
        const SDL_Rect enemySprite = enemy.getSpritePos();
        const std::string *enemyAtlas = enemy.getAtlasName();
        bool left = enemy.getDirection() == Direction::LEFT;
        SDL_Rect enemyWorldPos = {
            (enemyPos->x - viewPort.x) * scale,
            (enemyPos->y - viewPort.y) * scale,
            enemyPos->w * scale,
            enemyPos->h * scale
        };

        SDL_RendererFlip flip = SDL_FLIP_NONE;
        if (left)
        {
            flip = SDL_FLIP_HORIZONTAL;
        }

        if (enemy.isAlive())
        {
            SDL_RenderCopy(
                renderer,
                atlases[*enemyAtlas],
                enemy.getShadowPos(),
                &enemyWorldPos
            );
        }

        SDL_RenderCopyEx(
            renderer,
            atlases[*enemyAtlas],
            &enemySprite,
            &enemyWorldPos,
            0.0,
            nullptr,
            flip
        );
    }

    // Renders the player
    const Player *player = game->getPlayer();
    const SDL_Rect playerSprite = player->getSpritePos();
    const SDL_Rect *rawPlayerPos = player->getPosition();
    const std::string playerAtlas = player->getAtlasName();
    bool left = player->getDirection() == Direction::LEFT;

    SDL_Rect playerPos = *rawPlayerPos;
    playerPos.x = (rawPlayerPos->x - viewPort.x) * scale;
    playerPos.y = (rawPlayerPos->y - viewPort.y) * scale;
    playerPos.w *= scale;
    playerPos.h *= scale;

    SDL_RendererFlip flip = SDL_FLIP_NONE;
    if (left)
    {
        flip = SDL_FLIP_HORIZONTAL;
    }

    playerPos.y += scale; // Draw the shadow 1 pixel under

    SDL_RenderCopy(
        renderer,
        atlases[playerAtlas],
        player->getShadowPos(),
        &playerPos
    );

    playerPos.y -= scale; // Restore the original value

    bool lookingBack = player->getDirection() == Direction::BACK;
    if (!lookingBack)
    {
        SDL_RenderCopyEx(renderer, atlases[playerAtlas], &playerSprite, &playerPos, 
                     0.0, nullptr, flip);
    }

    // Renders the weapon
    if (player->isAttacking())
    {
        const std::pair<int, int> *offset = player->getSwordSpriteOffset();
        int spriteSize = player->getSpriteSize();

        // Sword position relative to the player to world pos.
        SDL_Rect swordPos;
        swordPos.x = (rawPlayerPos->x + offset->first - viewPort.x) * scale;
        swordPos.y = (rawPlayerPos->y + offset->second - viewPort.y) * scale;
        swordPos.w = 32 * scale;
        swordPos.h = 32 * scale;

        SDL_Rect swordSprite = {
            playerSprite.x,
            playerSprite.y + spriteSize,
            32,
            32
        };

        if (lookingBack)
        {
            flip = SDL_FLIP_VERTICAL;
            swordSprite.x = (swordSprite.x - 8 * spriteSize) * 2;
        }
        else
        {
            swordSprite.x *= 2;
        }

        SDL_RenderCopyEx(renderer, atlases[playerAtlas], &swordSprite, 
                         &swordPos, 0.0, nullptr, flip);

        flip = SDL_FLIP_NONE;
    }

    if (lookingBack)
    {
        SDL_RenderCopyEx(renderer, atlases[playerAtlas], &playerSprite, &playerPos, 
                     0.0, nullptr, flip);
    }

    // Render top layer map
    for (int y = startY; y < endY; ++y)
    {
        for (int x = startX; x < endX; ++x)
        {
            // Base Tiles
            uint16_t tileId = map->topMap[y * mapWidth + x];
            if (tileId == 0) continue;

            int animate = hasAnimation(tileId);

            int animationFrame = 
                game->getTileMap()->getAnimationFrameIndex(is2FrameAnimation(tileId));
            
            // Tile position in the PNG
            int i = (tileId + animationFrame * animate) % tilesPerRow * tileSize;
            int j = (tileId + animationFrame * animate) / tilesPerRow * tileSize;
            SDL_Rect tileTexture = {i, j, tileSize, tileSize};

            // Tile position in the world space.
            int posX = x * tileSize;
            int posY = y * tileSize;
            SDL_Rect tilePos = {
                (posX - viewPort.x) * scale,
                (posY - viewPort.y) * scale,
                tileSize * scale,
                tileSize * scale
            };

            SDL_RenderCopy(renderer, atlases[mapAtlas], &tileTexture, &tilePos);
        }
    }

    // Render Debug
    if (game->isInDebugMode())
    {
        // Player
        const SDL_Rect swordHitbox = player->getSwordHitbox();
        const SDL_Rect *playerCol  = player->getCollision();
        
        SDL_Rect swordWorldHitbox = {
            rawPlayerPos->x + swordHitbox.x,
            rawPlayerPos->y + swordHitbox.y,
            swordHitbox.w,
            swordHitbox.h
        };
        
        SDL_Rect playerWorldHitbox = {
            rawPlayerPos->x + playerCol->x,
            rawPlayerPos->y + playerCol->y,
            playerCol->w,
            playerCol->h
        };
        
        SDL_Color blue = { 0, 0, 255, 255 };
        SDL_Color green = { 0, 255, 0, 255 };
        if (player->isAttacking())
        {
            drawHitbox(swordWorldHitbox, *game->getCamera(), blue);
        }
        drawHitbox(playerWorldHitbox, *game->getCamera(), green);

        // Triggers
        const std::vector<TriggerZone> *objMap = game->getObjectMap();
        int size = objMap->size();
        for (int i = 0; i < size; ++i)
        {
            uint16_t tileId = (*objMap)[i].getTileId();
            SDL_Color color = { 255, 255, 255, 0 };
            switch (tileId)
            {
                case TRAP_TILE:
                    color = { 255, 0, 0, 255 };
                    break;
                case CHEST_NORMAL_TILE:
                case CHEST_BOSS_TILE:
                case SIGN_NORMAL_TILE:
                case SIGN_MOSSED_TILE:
                    color = { 0, 255, 255, 255 };
                    break;
                case WARP_OPEN_CAVE_GND_TILE:
                case WARP_OPEN_CAVE_WTR_TILE:
                case WARP_OPEN_CAVE_MFT_TILE:
                case WARP_OPEN_D_TILE:
                    color = { 230, 230, 230, 255 };
                    break;
                case BUSH_TILE:
                case CLAY_POT_TILE:
                    color = { 0, 0, 255, 255 };
                    break;
            }

            if (color.a == 0) continue;

            const SDL_Rect *trigger = (*objMap)[i].getArea();
            const SDL_Rect *position = (*objMap)[i].getPosition();
            SDL_Rect triggerHitbox = {
                position->x + trigger->x,
                position->y + trigger->y,
                trigger->w,
                trigger->h
            };

            drawHitbox(triggerHitbox, *game->getCamera(), color);
        }

        // Enemies
        for (const Enemy &enemy : *enemies)
        {
            if (!enemy.isActive())continue;
            
            const SDL_Rect *enemyPos = enemy.getPosition();
            const SDL_Rect *enemyCol = enemy.getHitBox();
            SDL_Rect enemyWorldPos = {
                enemyPos->x + enemyCol->x,
                enemyPos->y + enemyCol->y,
                enemyCol->w,
                enemyCol->h
            };

            SDL_Color color = { 255, 0, 0, 255 };
            drawHitbox(enemyWorldPos, *game->getCamera(), color);
        }

        // Permanent Items
        const std::array<Item, 128> *pItemPool = game->getPermItemPool();
        for (const Item &item : *pItemPool)
        {
            if (!item.isPickable()) continue;

            const SDL_Rect *itemPos = item.getPosition();
            const SDL_Rect *itemCol = item.getCollider();
            SDL_Rect itemWorldPos = {
                itemPos->x + itemCol->x,
                itemPos->y + itemCol->y,
                itemCol->w,
                itemCol->h
            };

            SDL_Color color = { 255, 255, 0, 255 };
            drawHitbox(itemWorldPos, *game->getCamera(), color);
        }

        // Temporal Items
        const std::array<Item, 256> *itemPool = game->getItemPool();
        for (const Item &item : *itemPool)
        {
            if (!item.isPickable()) continue;

            const SDL_Rect *itemPos = item.getPosition();
            const SDL_Rect *itemCol = item.getCollider();
            SDL_Rect itemWorldPos = {
                itemPos->x + itemCol->x,
                itemPos->y + itemCol->y,
                itemCol->w,
                itemCol->h
            };

            SDL_Color color = { 255, 255, 0, 255 };
            drawHitbox(itemWorldPos, *game->getCamera(), color);
        }
    }

    // Render UI
    if (game->textBoxVisible())
    {
        SDL_Rect tileTexture = { 0, 0, 240, 80 };
        SDL_Rect tilePos = { 0, 80 * scale, 240 * scale, 80 * scale };
        SDL_RenderCopy(
            renderer,
            atlases[game->getDialogueBoxName()],
            &tileTexture,
            &tilePos
        );
        
        drawText(game->getCurrentText(), 28 * scale, 109 * scale, 0);
    }

    if (player->getState() == StateMachine::ITEM_HOLD)
    {
        const std::array<Item, 256> *itemPool = game->getItemPool();
        
        int idx = game->getKeyItemPos();
        SDL_Rect tileTexture = (*itemPool)[idx].getSpritePos();
        
        int offset = (*itemPool)[idx].getOffset();

        SDL_Rect tilePos = playerPos;
        tilePos.y -= (16 + offset) * scale;

        SDL_RenderCopy(renderer, atlases[ITEM_ATLAS], &tileTexture, &tilePos);
    }

    // if (game->getState() == GameState::PLAYING)
    // Health counter
    const SDL_Rect *healthSprite = ui.getHealthSpritePos();
    const SDL_Rect *healthPos = ui.getHealthPos();
    SDL_Rect healthScreenPos = {
        healthPos->x * scale,
        healthPos->y * scale,
        healthPos->w * scale,
        healthPos->h * scale
    };

    int maxHealth = player->getMaxHealth();
    int currentHealth = player->getHealth();
    for (int i = 0; i < maxHealth; i += 4)
    {
        if (i != 0 && i % 40 == 0)
        {
            healthScreenPos.x = healthPos->x * scale;
            healthScreenPos.y += (ui.TILE_SIZE + 1) * scale;
        }
        SDL_Rect finalSprite = *healthSprite;
        if (currentHealth >= i + 4)
        {
            
        }
        else if (currentHealth > i)
        {
            int remaining = currentHealth - i;
            int step = 4 - remaining;
            finalSprite.x += step * ui.TILE_SIZE;
        }
        else
        {
            finalSprite.x += 4 * ui.TILE_SIZE;
        }

        SDL_RenderCopy(
            renderer,
            atlases[UI_ATLAS],
            &finalSprite,
            &healthScreenPos
        );

        healthScreenPos.x += ui.TILE_SIZE * scale;
    }

    // Rupee Icon
    const SDL_Rect *rupeeSprite = ui.getRupeeSpritePos();
    const SDL_Rect *rupeePos = ui.getRupeePos();
    SDL_Rect rupeeScreenPos = {
        rupeePos->x * scale,
        rupeePos->y * scale,
        rupeePos->w * scale,
        rupeePos->h * scale
    };

    SDL_RenderCopy(
        renderer,
        atlases[UI_ATLAS],
        rupeeSprite,
        &rupeeScreenPos
    );

    // Rupee counter
    char buf[32];
    int rupees = player->getRupeeCounter();
    SDL_itoa(rupees, buf, 10);

    int digits = static_cast<int>(SDL_strlen(buf));
    int charWidth = 7 * scale;

    drawText(
        buf,
        rupeeScreenPos.x - scale - (charWidth * digits),
        rupeeScreenPos.y + scale,
        0
    );

    // Updates the Render
    SDL_RenderPresent(renderer);
}

void RenderEngine::drawHitbox(const SDL_Rect &worldHitbox, 
                              const Camera &camera, SDL_Color color) const
{
    const SDL_Rect& cameraViewport = camera.getViewPort();

    SDL_Rect screenHitbox = {
        (worldHitbox.x - cameraViewport.x) * scale,
        (worldHitbox.y - cameraViewport.y) * scale,
        worldHitbox.w * scale,
        worldHitbox.h * scale
    };

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 100);
    SDL_RenderFillRect(renderer, &screenHitbox);

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
    SDL_RenderDrawRect(renderer, &screenHitbox);
}

bool RenderEngine::is2FrameAnimation(uint16_t tileId) const
{
    bool single = true;

    switch (tileId)
    {
        case blueFlower_TILE:
        case whiteFlower_TILE:
        case redMushroom_TILE:

        case waterFull_TILE:

        case groundLitTorch_TILE:
        case groundFlameTorch_TILE:
        case alchemicCircleUL_TILE:
        case alchemicCircleUR_TILE:
        case alchemicCircleDL_TILE:
        case alchemicCircleDR_TILE:
            single = false;
            break;
        default:
            single = true;
            break;
    }

    return single;
}

int RenderEngine::hasAnimation(uint16_t tileId) const
{
    bool animated = false;

    switch (tileId)
    {
        case waterFull_TILE:
        
        case waterInsideCornerUL_TILE:
        case waterInsideCornerDL_TILE:
        case waterInsideCornerUR_TILE:
        case waterInsideCornerDR_TILE:
        
        case waterOutsideCornerUL_TILE:
        case waterOutsideCornerDL_TILE:
        case waterOutsideCornerUR_TILE:
        case waterOutsideCornerDR_TILE:
        
        case waterSideU_TILE:
        case waterSideL_TILE:
        case waterSideR_TILE:
        case waterSideD_TILE:
        
        case blueFlower_TILE:
        case whiteFlower_TILE:
        case redMushroom_TILE:

        case groundLitTorch_TILE:
        case groundFlameTorch_TILE:
        case alchemicCircleUL_TILE:
        case alchemicCircleUR_TILE:
        case alchemicCircleDL_TILE:
        case alchemicCircleDR_TILE:
            animated = true;
            break;
        default:
            animated = false;
            break;
    }

    return animated;
}

void RenderEngine::setMapAtlas(const std::string &s)
{
    if (atlases.find(s) == atlases.end()) // If the texture is not loaded
    {
        loadTexture(s);
    }
}

std::vector<std::string> RenderEngine::parseText(const std::string &s) const
{
    std::vector<std::string> tokens;

    int len = s.length();
    for (int i = 0; i < len; ++i)
    {
        if (s[i] == '<' && i + 1 < len && s[i + 1] == '/') // </...>
        {
            size_t end = s.find('>', i);
            if (end != std::string::npos)
            {
                tokens.push_back(s.substr(i, end - i + 1));
                i = end;
                continue;
            }
        }
        
        unsigned char c = static_cast<unsigned char>(s[i]);
        if ((c & 0x80) == 0)
        {
            tokens.push_back(s.substr(i, 1));
        }
        else if ((c & 0xE0) == 0xC0 && i + 1 < len)
        {
            tokens.push_back(s.substr(i, 2));
            i += 1;
        }
        else if ((c & 0xF0) == 0xE0 && i + 2 < len)
        {
            tokens.push_back(s.substr(i, 3));
            i += 2;
        }
        else if ((c & 0xF8) == 0xF0 && i + 3 < len)
        {
            tokens.push_back(s.substr(i, 4));
            i += 3;
        }
    }

    return tokens;
}

void RenderEngine::drawText(const std::string &text, int x, int y, int size)
{
    static const std::unordered_map<std::string, SDL_Color> colorTags = {
        {"</red>",    {239,  63,  84, 255}},
        {"</green>",  {177, 210,  19, 255}},
        {"</blue>",   { 32, 240, 216, 255}},
        {"</yellow>", {232, 201,  48, 255}},
        {"</grey>",   {148, 142, 126, 255}},
        {"</white>",  {255, 255, 255, 255}},
        {"</>",       {255, 255, 255, 255}} // Reset tag
    };

    std::vector<std::string> tokens = parseText(text);

    SDL_Color currentColor = {255, 255, 255, 255};
    int cursorX = x;
    int cursorY = y;

    int glyphSizeW = 8 * scale;
    int glyphSizeH = 8 * scale;
    int letterSpacing = 0 * scale;
    int lineSpacing = 2 * scale;

    if (size == 0)
    {
        glyphSizeW = 6 * scale;
        letterSpacing = 1 * scale;
        lineSpacing = 3 * scale;
    }

    for (const auto &token : tokens)
    {
        if (token == "\n")
        {
            cursorX = x;
            cursorY += glyphSizeH + lineSpacing;
            continue;
        }

        auto colorIt = colorTags.find(token);
        if (colorIt != colorTags.end())
        {
            currentColor = colorIt->second;
            continue;
        }

        if (token == " ")
        {
            cursorX += glyphSizeW;
            continue;
        }

        SDL_Texture *tex = font.getTex(token, size);
        if (!tex)
        {
            tex = font.getTex("?", size);
        }

        SDL_SetTextureColorMod(
            tex,
            currentColor.r,
            currentColor.g,
            currentColor.b
        );

        SDL_Rect dstRect = { cursorX, cursorY, glyphSizeW, glyphSizeH };
        SDL_RenderCopy(renderer, tex, nullptr, &dstRect);

        cursorX += glyphSizeW + letterSpacing;
    }
}
