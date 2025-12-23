#include "collision.h"

int check_collision(const SDL_Rect *a, const SDL_Rect *b) {
    if (!a || !b) return 0;
    return (a->x < b->x + b->w &&
            a->x + a->w > b->x &&
            a->y < b->y + b->h &&
            a->y + a->h > b->y);
}
