#include "RenderEngine.h"
#include <SDL2/SDL_rect.h>
#include <cstdint>

RenderEngine::RenderEngine() {}
RenderEngine::~RenderEngine() {}

int RenderEngine::init(const char *title, int width, int height, int _scale)
{
    scale        = _scale;
    screenWidth  = width;
    screenHeight = height;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "Error initializing SDL2: " << SDL_GetError() << std::endl;
        return 1;
    }

    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width * scale,
        height * scale,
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
        if (!data.isEnabled()) continue;
        
        uint16_t tileId = data.getTileId();
        if (tileId == bush || tileId == cutBush) continue;
        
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

    // Render Enemies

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
        swordPos.w = spriteSize * scale;
        swordPos.h = spriteSize * scale;

        SDL_Rect swordSprite = playerSprite;
        swordSprite.y += spriteSize;

        SDL_RenderCopyEx(renderer, atlases[playerAtlas], &swordSprite, 
                         &swordPos, 0.0, nullptr, flip);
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

        // Objects
        //const MapData *mapData = game->getTileMap()->getCurrentMap();
        //int size = mapData->objectMap.size();
        //for (int i = 0; i < size; ++i)
        //{
        //    const SDL_Rect *trigger = &mapData->objectMap[i].trigger.area;
        //    const SDL_Rect *position = &mapData->objectMap[i].position;
        //    SDL_Rect objectHitbox = {
        //        position->x + trigger->x,
        //        position->y + trigger->y,
        //        trigger->w,
        //        trigger->h
        //    };
        //    SDL_Color color = { 255, 255, 255, 255 };
//
        //    switch (mapData->objectMap[i].tileId)
        //    {
        //        case TRAP:
        //            color = { 255, 0, 0, 255 };
        //            break;
        //        case CHEST:
        //        case SIGN_NORMAL:
        //        case SIGN_MOSSED:
        //            color = { 0, 255, 255, 255 };
        //            break;
        //        case WARP_OPEN_CAVE_GND:
        //        case WARP_OPEN_CAVE_WTR:
        //        case WARP_OPEN_CAVE_MFT:
        //            color = { 255, 0, 255, 255 };
        //            break;
        //        case bush:
        //            color = { 0, 0, 255, 255 };
        //            break;
        //    }
//
        //    drawHitbox(objectHitbox, *game->getCamera(), color);
        //}

        // Triggers
        const std::vector<TriggerZone> *objMap = game->getObjectMap();
        int size = objMap->size();
        for (int i = 0; i < size; ++i)
        {
            uint16_t tileId = (*objMap)[i].getTileId();
            SDL_Color color = { 255, 255, 255, 255 };
            switch (tileId)
            {
                case TRAP:
                    color = { 255, 0, 0, 255 };
                    break;
                case CHEST:
                case SIGN_NORMAL:
                case SIGN_MOSSED:
                    color = { 0, 255, 255, 255 };
                    break;
                case WARP_OPEN_CAVE_GND:
                case WARP_OPEN_CAVE_WTR:
                case WARP_OPEN_CAVE_MFT:
                    color = { 255, 0, 255, 255 };
                    break;
                case bush:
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
    }

    // Render UI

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
        case blueFlower:
        case whiteFlower:
        case redMushroom:

        case waterFull:

        case groundLitTorch:
        case groundFlameTorch:
        case alchemicCircleUL:
        case alchemicCircleUR:
        case alchemicCircleDL:
        case alchemicCircleDR:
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

    if (currentMapAtlas == OVER_WORLD_01)
    {
        switch (tileId)
        {
            case waterFull:
            
            case waterInsideCornerUL:
            case waterInsideCornerDL:
            case waterInsideCornerUR:
            case waterInsideCornerDR:
            
            case waterOutsideCornerUL:
            case waterOutsideCornerDL:
            case waterOutsideCornerUR:
            case waterOutsideCornerDR:
            
            case waterSideU:
            case waterSideL:
            case waterSideR:
            case waterSideD:
            
            case blueFlower:
            case whiteFlower:
            case redMushroom:
                animated = true;
                break;
            default:
                animated = false;
                break;
        }
    }
    else if (currentMapAtlas == DUNGEON_01)
    {
        switch (tileId)
        {
            case groundLitTorch:
            case groundFlameTorch:
            case alchemicCircleUL:
            case alchemicCircleUR:
            case alchemicCircleDL:
            case alchemicCircleDR:
                animated = true;
                break;
            default:
                animated = false;
                break;
        }
    }

    return animated;
}

void RenderEngine::setMapAtlas(const std::string &s)
{
    if (s == "assets/worldAtlas_1.png") currentMapAtlas = OVER_WORLD_01;
    else if (s == "assets/dungeonAtlas_1.png") currentMapAtlas = DUNGEON_01;
    else currentMapAtlas = OVER_WORLD_01;

    if (atlases.find(s) == atlases.end()) // If the texture is not loaded
    {
        loadTexture(s);
    }
}
