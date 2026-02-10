#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <iostream>

#define TITLE "Image viewer"
#define WINDOW_WIDTH 700
#define WINDOW_HIEGHT 700

bool Initialize();

struct CoreApp {
    SDL_Window* window;
    SDL_Renderer* renderer;
};

void CleanUpCoreApp(struct CoreApp* coreapp);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./img_viewer <image_file>\n";
        return -1;
    }

    if (!Initialize()) return -1;
    std::cout<<"[+] SDL2/SDL_image initialized.\n";

    // CoreApp setup
    struct CoreApp coreapp = {
        .window = NULL,
        .renderer = NULL 
    };
    
    coreapp.window = SDL_CreateWindow(TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                                    WINDOW_WIDTH, WINDOW_HIEGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    coreapp.renderer = SDL_CreateRenderer(coreapp.window, -1, SDL_RENDERER_ACCELERATED);
    if (!coreapp.window) {
        std::cerr << "[-] Unable to create window. Error: " << SDL_GetError();

        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    if (!coreapp.renderer) {
        std::cerr << "[-] Unable to create renderer. Error: " << SDL_GetError();

        SDL_DestroyWindow(coreapp.window);
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Load texture
    SDL_Texture* texture = IMG_LoadTexture(coreapp.renderer, argv[1]);
    if (!texture) {
        std::cout << "[-] Failed to load image file. Error:" << IMG_GetError() <<std::endl;
        return -1;
    }

    // Main loop
    bool running = true;
    SDL_Event ev;
    
    SDL_Rect dst = {.x=0, .y=0, .w=700, .h=700};
    
    while (running) {
        while (SDL_PollEvent(&ev)) {
            switch (ev.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                case SDL_MOUSEWHEEL: {
                    float zoomFactor = 1.1f; // 10% zoom
                    int mouseX, mouseY;
                    SDL_GetMouseState(&mouseX, &mouseY);

                    // Relative position of mouse inside the image
                    float relX = float(mouseX - dst.x) / dst.w;
                    float relY = float(mouseY - dst.y) / dst.h;

                    // Apply zoom
                    if (ev.wheel.y > 0) {        // scroll up -> zoom in
                        dst.w = int(dst.w * zoomFactor);
                        dst.h = int(dst.h * zoomFactor);
                    } else if (ev.wheel.y < 0) { // scroll down -> zoom out
                        dst.w = int(dst.w / zoomFactor);
                        dst.h = int(dst.h / zoomFactor);
                    }

                    // Adjust x and y to keep cursor pointing at same spot in image
                    dst.x = mouseX - int(relX * dst.w);
                    dst.y = mouseY - int(relY * dst.h);

                    break;
                }
            }
        }

        SDL_SetRenderDrawColor(coreapp.renderer, 50, 50, 50, 255);
        SDL_RenderClear(coreapp.renderer);
        SDL_RenderCopy(coreapp.renderer, texture, NULL, &dst);

        SDL_RenderPresent(coreapp.renderer);
    }
    
    SDL_DestroyTexture(texture);
    CleanUpCoreApp(&coreapp);
    IMG_Quit();
    SDL_Quit();
    return 0;
}

bool Initialize() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cerr << "[-] Unable to init SDL2. Error: " << SDL_GetError();
        return false;
    }
    if (IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) != (IMG_INIT_PNG | IMG_INIT_JPG)) {
        std::cerr << "[-] Unable to init SDL2 image. Error: " << IMG_GetError();
        return false;
    }
    return true;
}

void CleanUpCoreApp(struct CoreApp* coreapp) {
    SDL_DestroyRenderer(coreapp->renderer);
    SDL_DestroyWindow(coreapp->window);
}
