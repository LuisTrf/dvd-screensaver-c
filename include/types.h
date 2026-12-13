#pragma once

#include <SDL3/SDL.h>

typedef struct fvec2_t {
    float x;
    float y;
} fvec2;

typedef struct ivec2_t {
    int x;
    int y;
} ivec2;

typedef enum TEXTURE_ID {
    TID_DVD
} TEXTURE_ID;

typedef struct texture_hash_t {
    TEXTURE_ID key;
    SDL_Texture* value;
} texture_hash;