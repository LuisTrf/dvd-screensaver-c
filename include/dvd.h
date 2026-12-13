#pragma once

#include <stdbool.h>
#include "types.h"

typedef struct dvd_t {
    fvec2 pos;
    ivec2 dim;
    fvec2 velocity;
    TEXTURE_ID tid;
} dvd;

dvd* dvd_create(void);
void dvd_destroy(dvd* p_obj);