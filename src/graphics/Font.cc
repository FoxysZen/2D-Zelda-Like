#include "Font.h"
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <iostream>

Font::Font() {}

Font::~Font()
{
    for (const auto &data : mediumCharMap)
    {
        SDL_DestroyTexture(data.second);
    }
    for (const auto &data : smallCharMap)
    {
        SDL_DestroyTexture(data.second);
    }
}

void Font::init(SDL_Renderer *renderer)
{
    SDL_Surface *smallSurface = SDL_CreateRGBSurfaceWithFormat(
            0, 6, 8, 32, SDL_PIXELFORMAT_RGBA8888);
    if (!smallSurface)
    {
        std::cout << "[Font] SmallSurface could not be created\n";
        return;
    }

    uint32_t sWhite = SDL_MapRGBA(smallSurface->format, 255, 255, 255, 255);
    uint32_t sTransparent = SDL_MapRGBA(smallSurface->format, 0, 0, 0, 0);
    uint32_t *sPixels = static_cast<uint32_t*>(smallSurface->pixels);

    int j = 0;
    for (const auto &character : smallFont)
    {
        SDL_LockSurface(smallSurface);
        int size = character.size();
        for (int i = 0; i < size; ++i)
        {
            sPixels[i] = (character[i] == 1) ? sWhite : sTransparent;
        }
        SDL_UnlockSurface(smallSurface);
        smallCharMap[(std::string)smallSymbols[j]] = 
            SDL_CreateTextureFromSurface(renderer, smallSurface);
        ++j;
    }
    SDL_FreeSurface(smallSurface);

    SDL_Surface *mediumSurface = SDL_CreateRGBSurfaceWithFormat(
            0, 8, 8, 32, SDL_PIXELFORMAT_RGBA8888);
    if (!mediumSurface)
    {
        std::cout << "[Font] MediumSurface could not be created\n";
        return;
    }

    uint32_t mWhite = SDL_MapRGBA(mediumSurface->format, 255, 255, 255, 255);
    uint32_t mTransparent = SDL_MapRGBA(mediumSurface->format, 0, 0, 0, 0);
    uint32_t *mPixels = static_cast<uint32_t*>(mediumSurface->pixels);

    j = 0;
    for (const auto &character : mediumFont)
    {
        SDL_LockSurface(mediumSurface);
        int size = character.size();
        for (int i = 0; i < size; ++i)
        {
            mPixels[i] = (character[i] == 1) ? mWhite : mTransparent;
        }
        SDL_UnlockSurface(mediumSurface);
        mediumCharMap[(std::string)mediumSymbols[j]] = 
            SDL_CreateTextureFromSurface(renderer, mediumSurface);
        ++j;
    }
    SDL_FreeSurface(mediumSurface);
}

SDL_Texture *Font::getTex(const std::string &s, int size)
{
    if (size == 0) return smallCharMap[s];
    else if(size == 1) return mediumCharMap[s];

    return mediumCharMap[s];
}
