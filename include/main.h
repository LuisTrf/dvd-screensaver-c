#pragma once

#include "types.h"
#include "dvd.h"

typedef struct AppState {
    SDL_Window *window;
    SDL_Renderer *renderer;
    texture_hash* texture_map;
    dvd* dvd;
    float previous_frame_time;
} AppState;