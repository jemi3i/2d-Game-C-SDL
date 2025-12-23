#ifndef COLLISION_H
#define COLLISION_H

#include <SDL/SDL.h>

/* Retourne 1 si les deux rectangles se chevauchent (AABB), 0 sinon */
int check_collision(const SDL_Rect *a, const SDL_Rect *b);

#endif /* COLLISION_H */
