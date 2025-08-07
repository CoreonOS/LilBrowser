#ifndef GUI_HPP
#define GUI_HPP

#include <SDL.h>

// Inicializa SDL, crea ventana y renderer.
// Devuelve true si todo ok, false si error.
bool init_gui(SDL_Window** window, SDL_Renderer** renderer, int width, int height);

// Renderiza la ventana con el cuadrado rojo centrado.
void render_gui(SDL_Renderer* renderer, int width, int height);

// Destruye renderer, ventana y SDL.
void destroy_gui(SDL_Window* window, SDL_Renderer* renderer);

#endif
