#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h> // -> NUEVO: Necesario para usar sprintf y formatear el texto

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;
    if (TTF_Init() == -1) {
        SDL_Log("No se pudo inicializar SDL_ttf: %s", TTF_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("SDL2 Drag and Drop + Texto", 
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                                          SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font* font = TTF_OpenFont("arial.ttf", 24);
    if (!font) {
        SDL_Log("No se pudo cargar la fuente: %s. ¡Asegúrate de que el archivo existe!", TTF_GetError());
    }

    // Texto estático original (¡Hola Mundo!)
    SDL_Color textColor = {255, 255, 255, 255};
    SDL_Surface* textSurface = TTF_RenderText_Blended(font, "¡Hola Mundo desde SDL2!", textColor);
    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect textRect = { .x = 50, .y = 50, .w = textSurface->w, .h = textSurface->h };
    SDL_FreeSurface(textSurface);

    // -> NUEVO: Variables para la leyenda de coordenadas dinámicas
    SDL_Texture* coordTexture = NULL;
    SDL_Rect coordRect = {0, 0, 0, 0};
    char coordBuffer[50]; // Buffer para guardar el texto "X: ... Y: ..."

    // Cuadrado drag and drop
    SDL_Rect box = { .x = 350, .y = 250, .w = 100, .h = 100 };
    bool is_dragging = false;
    int offset_x = 0, offset_y = 0;
    bool quit = false;
    SDL_Event event;

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) quit = true;
            
            else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int mouse_x = event.button.x;
                int mouse_y = event.button.y;

                if (mouse_x >= box.x && mouse_x <= (box.x + box.w) &&
                    mouse_y >= box.y && mouse_y <= (box.y + box.h)) {
                    is_dragging = true;
                    offset_x = mouse_x - box.x;
                    offset_y = mouse_y - box.y;
                }
            }
            else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                is_dragging = false;
            }
            else if (event.type == SDL_MOUSEMOTION && is_dragging) {
                box.x = event.motion.x - offset_x;
                box.y = event.motion.y - offset_y;
            }
        }

        // -------------------------------------------------------------
        // -> NUEVO: ACTUALIZACIÓN DINÁMICA DE LA LEYENDA (Coordenadas)
        // -------------------------------------------------------------
        // 1. Creamos la cadena de texto con la posición actual de la ventana
        sprintf(coordBuffer, "Box X: %d, Y: %d", box.x, box.y);

        // 2. Destruimos la textura anterior para evitar fugas de memoria (Memory Leaks)
        if (coordTexture) {
            SDL_DestroyTexture(coordTexture);
        }

        // 3. Creamos la nueva superficie y textura con los datos actualizados
        SDL_Surface* coordSurface = TTF_RenderText_Blended(font, coordBuffer, textColor);
        if (coordSurface) {
            coordTexture = SDL_CreateTextureFromSurface(renderer, coordSurface);
            
            // 4. Calcular posición en la ESQUINA SUPERIOR DERECHA
            coordRect.w = coordSurface->w;
            coordRect.h = coordSurface->h;
            coordRect.x = SCREEN_WIDTH - coordRect.w - 20; // Ancho de pantalla - ancho del texto - 20px de margen
            coordRect.y = 20;                              // 20px de margen desde el tope superior

            SDL_FreeSurface(coordSurface);
        }
        // -------------------------------------------------------------

        // Renderizado
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // Dibujar el texto estático
        if (textTexture) {
            SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
        }

        // -> NUEVO: Dibujar la leyenda de coordenadas en la esquina superior derecha
        if (coordTexture) {
            SDL_RenderCopy(renderer, coordTexture, NULL, &coordRect);
        }

        // Dibujar el cuadrado
        if (is_dragging) SDL_SetRenderDrawColor(renderer, 46, 204, 113, 255);
        else SDL_SetRenderDrawColor(renderer, 52, 152, 219, 255);
        SDL_RenderFillRect(renderer, &box);

        SDL_RenderPresent(renderer);
    }

    // Limpieza
    if (textTexture) SDL_DestroyTexture(textTexture);
    if (coordTexture) SDL_DestroyTexture(coordTexture); // -> NUEVO
    if (font) TTF_CloseFont(font);
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    
    TTF_Quit();
    SDL_Quit();

    return 0;
}