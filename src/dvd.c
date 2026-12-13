#include <stdlib.h>
#include "../include/constants.h"
#include "../include/dvd.h"

dvd* dvd_create(void){
    dvd obj = {
        {0.f, 0.f},
        {DVD_WIDTH, DVD_HEIGHT},
        {DVD_X_VELOCITY, DVD_Y_VELOCITY},
        TID_DVD
    };
    dvd *p_obj = malloc(sizeof(dvd));
    if (p_obj == NULL){
        abort();
    }
    *p_obj = obj;
    return p_obj;
}

void dvd_destroy(dvd* p_obj){
    free(p_obj);
    p_obj = NULL;
}
