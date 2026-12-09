#include "Font.h"
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <iostream>

Font::Font() {}

Font::~Font()
{
    for (auto data : charMap)
    {
        SDL_DestroyTexture(data.second);
    }
}

void Font::init(SDL_Renderer *renderer)
{
    int j = 0;
    SDL_Surface *surface = SDL_CreateRGBSurfaceWithFormat(
            0, 8, 8, 32, SDL_PIXELFORMAT_RGBA8888);
    if (!surface)
    {
        std::cout << "[Font] Surface could not be created\n";
        return;
    }

    uint32_t white = SDL_MapRGBA(surface->format, 255, 255, 255, 255);
    uint32_t transparent = SDL_MapRGBA(surface->format, 0, 0, 0, 0);
    uint32_t *pixels = static_cast<uint32_t*>(surface->pixels);

    for (const auto &character : font)
    {
        SDL_LockSurface(surface);
        int size = character.size();
        for (int i = 0; i < size; ++i)
        {
            pixels[i] = (character[i] == 1) ? white : transparent;
        }
        SDL_UnlockSurface(surface);
        charMap[(std::string)symbols[j]] = 
            SDL_CreateTextureFromSurface(renderer, surface);
        ++j;
    }
    SDL_FreeSurface(surface);
}

SDL_Texture *Font::getTex(const std::string &s)
{
    return charMap[s];
}
