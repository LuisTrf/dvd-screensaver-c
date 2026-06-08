#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "../include/constants.h"


struct dvd {
    float x;
    float y;
    float width;
    float height;
    float x_velocity;
    float y_velocity;
    SDL_Texture *texture;
} dvd;

SDL_Window* window;
SDL_Renderer* renderer;


int initialize_window(void){
    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Error initializing SDL: %s\n", SDL_GetError());
        return false;
    }
    window = SDL_CreateWindow(
        NULL,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_BORDERLESS
    );
    if (!window){
        SDL_Log("Error initializing window: %s\n", SDL_GetError());
        return false;
    }
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    renderer = SDL_CreateRenderer(
        window,
        NULL
    );
    if (!renderer){
        SDL_Log("Error initializing renderer: %s\n", SDL_GetError());
        return false;
    }
    return true;
}

void load_texture(void){
    SDL_Surface *surface = SDL_LoadPNG("resources/DVD_logo.png");
    dvd.texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
}

void initialize_dvd(void){
    dvd.x = WINDOW_WIDTH/2.f - DVD_WIDTH/2.f;
    dvd.y = WINDOW_HEIGHT/2.f - DVD_HEIGHT/2.f;
    dvd.width = DVD_WIDTH;
    dvd.height = DVD_HEIGHT;
    dvd.x_velocity = DVD_X_VELOCITY;
    dvd.y_velocity = DVD_Y_VELOCITY;
    load_texture();
}

/*
false on quit; true on no quit
*/
int process_quit_input(void){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        switch (event.type){
            case SDL_EVENT_QUIT:
                return false;
            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_ESCAPE){
                    return false;
                }
        }
    }
    return true;
}


int previous_frame_time;
int update(void){
    float time_to_wait = (float)TARGET_FRAME_TIME - (SDL_GetTicks() - previous_frame_time);
    if (time_to_wait > 0 && time_to_wait < (float)TARGET_FRAME_TIME){
        SDL_Delay(time_to_wait);
    }
    float delta_time = (SDL_GetTicks() - previous_frame_time)/1000.f;
    previous_frame_time = SDL_GetTicks();

    bool bounced = false;
    float tr_corner_x = dvd.x + DVD_WIDTH;
    float bl_corner_y = dvd.y + DVD_HEIGHT;
    if (tr_corner_x + dvd.x_velocity * delta_time > WINDOW_WIDTH || dvd.x + dvd.x_velocity * delta_time < 0){
        dvd.x_velocity = -dvd.x_velocity;
        bounced = true;
    }
    dvd.x += dvd.x_velocity * delta_time;
    if (bl_corner_y + dvd.y_velocity * delta_time > WINDOW_HEIGHT || dvd.y + dvd.y_velocity * delta_time < 0){
        dvd.y_velocity = -dvd.y_velocity;
        bounced = true;
    }
    dvd.y += dvd.y_velocity * delta_time;
    return bounced;
}

void render(bool bounced){
    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255
    );
    SDL_RenderClear(renderer);

    SDL_FRect dvd_rect = {
        dvd.x,
        dvd.y,
        dvd.width,
        dvd.height
    };
    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255
    );
    SDL_RenderFillRect(renderer, &dvd_rect);
    if (bounced){
        SDL_SetTextureColorMod(dvd.texture, rand()%256, rand()%256, rand()%256);
    }
    SDL_RenderTexture(renderer, dvd.texture, NULL, &dvd_rect);

    SDL_RenderPresent(renderer);
}

void teardown(void){
    SDL_DestroyTexture(dvd.texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(void){
    bool running = initialize_window();
    bool bounced;
    initialize_dvd();
    srand(time(NULL));
    while (running){
        running = process_quit_input();
        bounced = update();
        render(bounced);
    }
    teardown();
}