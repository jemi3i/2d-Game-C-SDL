#ifndef MONSTER_H
#define MONSTER_H

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_rotozoom.h>

typedef struct {
	SDL_Surface *img;
	SDL_Surface *imgScaled;
	SDL_Rect posimg;      /* Position dans le spritesheet */
	SDL_Rect posscreen;   /* Position à l'écran */

	float scale;          /* Échelle (0.5 = 50%) */
	int spriteWidth;      /* Largeur totale du spritesheet */
	int spriteHeight;     /* Hauteur du spritesheet */
	int nbFrames;         /* Nombre de frames */

	int direction;        /* -1 = gauche, 1 = droite */
	float speed;          /* Vitesse de déplacement */
	int ground;           /* Position Y du sol */

	int animCounter;      /* Compteur pour l'animation */
	int animSpeed;        /* Vitesse d'animation */

	int patrolLeft;       /* Limite gauche de patrouille */
	int patrolRight;      /* Limite droite de patrouille */
	int facingLeft;       /* Regarde à gauche */
} monster;

/* Fonctions du monstre */
void init_monster(monster *m, int x, int patrolL, int patrolR);
void update_monster(monster *m);
void render_monster(const monster *m, SDL_Surface *screen);
void free_monster(monster *m);

#endif /* MONSTER_H */
