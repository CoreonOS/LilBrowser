/*
    Develop a GUI of lilbrowser

    @items:
    - HEADER (NAV)
    - MAIN
    - FOOTER

    SDL2 and Nuklear
*/

#include "../includes/gui.hpp"
#include <iostream>
#include <algorithm>

bool init_gui(SDL_Window** window, SDL_Renderer** renderer, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL could not be initialized!" << std::endl
                  << "SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

#if defined linux && SDL_VERSION_ATLEAST(2, 0, 8)
    SDL_SetHint(SDL_HINT_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR, "0");
#endif

    *window = SDL_CreateWindow("Basic C++ SDL project",
                               SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                               width, height,
                               SDL_WINDOW_SHOWN);

    if (!*window) {
        std::cout << "Window could not be created!" << std::endl
                  << "SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
    if (!*renderer) {
        std::cout << "Renderer could not be created!" << std::endl
                  << "SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    return true;
}

void render_gui(SDL_Renderer* renderer, int width, int height) {
    // Blanco para limpiar pantalla
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Cuadrado rojo centrado
    SDL_Rect squareRect;
    squareRect.w = std::min(width, height) / 2;
    squareRect.h = std::min(width, height) / 2;
    squareRect.x = width / 2 - squareRect.w / 2;
    squareRect.y = height / 2 - squareRect.h / 2;

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &squareRect);

    SDL_RenderPresent(renderer);
}

void destroy_gui(SDL_Window* window, SDL_Renderer* renderer) {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

