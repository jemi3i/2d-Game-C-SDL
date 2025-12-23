#ifndef MONSTER_H
#define MONSTER_H

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_rotozoom.h>
#include "config.h"
#include "player.h"  /* Pour Sprite et load_and_scale */

typedef struct {
	Sprite sprite;
	SDL_Rect posscreen;

	float scale;
	int direction;        /* -1=gauche, 1=droite */
	int facingLeft;
	int ground;
	float speed;

	int animCounter;
	int animSpeed;

	int patrolLeft;
	int patrolRight;

	/* Vies */
	int vie;
} monster;

void init_monster(monster *m, int x, int patrolL, int patrolR);
void update_monster(monster *m);
void render_monster(const monster *m, SDL_Surface *screen);
void free_monster(monster *m);
void damage_monster(monster *m, int damage);

#endif /* MONSTER_H */
