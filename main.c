#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h> // <--- Nueva biblioteca para texto
#include <stdbool.h>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

int main(int argc, char* argv[]) {
    // Inicializar SDL2 y SDL_ttf
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;
    if (TTF_Init() == -1) { // <--- Inicializar el sistema de texto
        SDL_Log("No se pudo inicializar SDL_ttf: %s", TTF_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("SDL2 Drag and Drop + Texto", 
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                                          SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // -------------------------------------------------------------
    // CONFIGURACIÓN DEL TEXTO
    // -------------------------------------------------------------
    // 1. Cargar la fuente (Asegúrate de tener "fuente.ttf" en la carpeta)
    TTF_Font* font = TTF_OpenFont("arial.ttf", 24); // Nombre y tamaño de letra
    if (!font) {
        SDL_Log("No se pudo cargar la fuente: %s. ¡Asegúrate de que el archivo existe!", TTF_GetError());
        // Si no tienes fuente, creamos una ventana igual pero avisamos
    }

    // 2. Crear una superficie con el texto (Color blanco)
    SDL_Color textColor = {255, 255, 255, 255};
    SDL_Surface* textSurface = TTF_RenderText_Blended(font, "¡Hola Mundo desde SDL2!", textColor);
    
    // 3. Convertir esa superficie en una textura que la tarjeta gráfica entienda
    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);

    // 4. Definir dónde se va a dibujar el texto (Posición x=50, y=50)
    // Usamos las dimensiones reales del texto generado automáticamente
    SDL_Rect textRect = { .x = 50, .y = 50, .w = textSurface->w, .h = textSurface->h };

    // Ya no necesitamos la superficie, la liberamos para ahorrar memoria
    SDL_FreeSurface(textSurface);
    // -------------------------------------------------------------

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

        // Renderizado
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // Dibujar el texto en la pantalla
        if (textTexture) {
            SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
        }

        // Dibujar el cuadrado
        if (is_dragging) SDL_SetRenderDrawColor(renderer, 46, 204, 113, 255);
        else SDL_SetRenderDrawColor(renderer, 52, 152, 219, 255);
        SDL_RenderFillRect(renderer, &box);

        SDL_RenderPresent(renderer);
    }

    // Limpieza
    if (textTexture) SDL_DestroyTexture(textTexture);
    if (font) TTF_CloseFont(font);
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    
    TTF_Quit(); // Cerrar SDL_ttf
    SDL_Quit();

    return 0;
}