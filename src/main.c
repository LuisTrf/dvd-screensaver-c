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

#define STB_DS_IMPLEMENTATION
#include "../vendored/stb/stb_ds.h"

#include "../include/constants.h"
#include "../include/types.h"
#include "../include/dvd.h"
#include "../include/main.h"

SDL_Texture* texture_load_from_png(SDL_Renderer *renderer, char* fp){
    SDL_Surface *surface = SDL_LoadPNG(fp);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    return texture;
}

texture_hash* texture_map_create(SDL_Renderer *renderer){
    texture_hash* texture_map = NULL;
    hmput(texture_map, TID_DVD, texture_load_from_png(renderer, "../resources/DVD_logo.png"));
    return texture_map;
}

void texture_map_destroy(texture_hash* texture_map){
    SDL_DestroyTexture(hmget(texture_map, TID_DVD));
    hmfree(texture_map);
    texture_map = NULL;
}

SDL_Window* window_create(void){
    SDL_Window *window = SDL_CreateWindow(
        NULL,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_BORDERLESS
    );
    if (!window){
        SDL_Log("Error initializing window: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    return window;
}

void window_destroy(SDL_Window *window){
    SDL_DestroyWindow(window);
    window = NULL;
}

SDL_Renderer* renderer_create(SDL_Window *window){
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        NULL
    );
    if (!renderer){
        SDL_Log("Error initializing renderer: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    return renderer;
}

void renderer_destroy(SDL_Renderer *renderer){
    SDL_DestroyRenderer(renderer);
    renderer = NULL;
}

AppState* app_create(void){
    AppState as;
    as.window = window_create();
    as.renderer = renderer_create(as.window);
    as.texture_map = texture_map_create(as.renderer);
    as.dvd = dvd_create();
    as.previous_frame_time = SDL_GetTicks();
    AppState *p_as = malloc(sizeof(AppState));
    if (p_as == NULL){
        abort();
    }
    *p_as = as;
    return p_as;
}

void app_destroy(AppState *as){
    dvd_destroy(as->dvd);
    texture_map_destroy(as->texture_map);
    renderer_destroy(as->renderer);
    window_destroy(as->window);
    free(as);
    as = NULL;
}

bool input_process(void){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        switch (event.type){
            case SDL_EVENT_QUIT:
                return APP_ENDED;
            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_ESCAPE){
                    return APP_ENDED;
                }
        }
    }
    return APP_RUNNING;
}

bool update(dvd *dvd, float *p_previous_frame_time){
    float pft = *p_previous_frame_time;
    float time_to_wait = (float)TARGET_FRAME_TIME - (SDL_GetTicks() - pft);
    if (time_to_wait > 0 && time_to_wait < (float)TARGET_FRAME_TIME){
        SDL_Delay(time_to_wait);
    }
    float delta_time = (SDL_GetTicks() - pft)/1000.f;
    *p_previous_frame_time = SDL_GetTicks();

    bool bounced = false;
    float tr_corner_x = dvd->pos.x + dvd->dim.x;
    float bl_corner_y = dvd->pos.y + dvd->dim.y;
    if (tr_corner_x + dvd->velocity.x * delta_time > WINDOW_WIDTH || dvd->pos.x + dvd->velocity.x * delta_time < 0){
        dvd->velocity.x *= -1;
        bounced = true;
    }
    dvd->pos.x += dvd->velocity.x * delta_time;
    if (bl_corner_y + dvd->velocity.y * delta_time > WINDOW_HEIGHT || dvd->pos.y + dvd->velocity.y * delta_time < 0){
        dvd->velocity.y *= -1;
        bounced = true;
    }
    dvd->pos.y += dvd->velocity.y * delta_time;
    return bounced;
}

void render(SDL_Renderer *renderer, texture_hash* texture_map, dvd *dvd, bool bounced){
    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255
    );
    SDL_RenderClear(renderer);
    SDL_FRect dvd_rect = {
        dvd->pos.x,
        dvd->pos.y,
        dvd->dim.x,
        dvd->dim.y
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
        SDL_SetTextureColorMod(hmget(texture_map, dvd->tid), rand()%256, rand()%256, rand()%256);
    }
    SDL_RenderTexture(renderer, hmget(texture_map, dvd->tid), NULL, &dvd_rect);
    SDL_RenderPresent(renderer);
}

int main(int argc, char **argv){
    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Error initializing SDL: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    AppState *as = app_create();
    bool running = APP_RUNNING;
    bool bounced = false;
    srand(time(NULL));
    while (running){
        running = input_process();
        bounced = update(as->dvd, &as->previous_frame_time);
        render(as->renderer, as->texture_map, as->dvd, bounced);
    }
    app_destroy(as);
    SDL_Quit();
}