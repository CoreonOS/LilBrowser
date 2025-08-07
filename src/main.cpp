/*
    (C) Copyright 2025 by DrxCode
    All rights reserved.

    Permission to use, copy, modify, and distribute this software
    and its documentation for any purpose and without fee is hereby
    granted, provided that the above copyright notice appear in all
    copies and that both that copyright notice and this permission
    notice appear in supporting documentation, and that the name of
    DrxCode not be used in advertising or publicity pertaining to
    distribution of the software without specific, written prior
    permission.

    THE SOFTWARE IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND,
    EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
    OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
    NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
    HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
    WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
    FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
    OTHER DEALINGS IN THE SOFTWARE.
*/

#include <iostream>
#include "../includes/gui.hpp"


#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!init_gui(&window, &renderer, SCREEN_WIDTH, SCREEN_HEIGHT)) {
        return 1; // error al inicializar
    }

    bool quit = false;
    SDL_Event e;

    while (!quit) {
        // Usar SDL_PollEvent para no bloquear y poder renderizar continuamente
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }

        render_gui(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);

        // Limitar FPS un poco
        SDL_Delay(16); // ~60 fps
    }

    destroy_gui(window, renderer);
    return 0;
}
