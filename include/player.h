#ifndef PLAYER_H
#define PLAYER_H

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_rotozoom.h>
#include "config.h"

/* ===== Structure Sprite (réutilisable) ===== */
typedef struct {
	SDL_Surface *img;        /* Image originale */
	SDL_Surface *scaled;     /* Image redimensionnée/flippée */
	SDL_Rect frame;          /* Frame courante dans le spritesheet */
	int width;               /* Largeur totale du spritesheet */
	int height;              /* Hauteur totale du spritesheet */
	int nbFrames;            /* Nombre de frames */
} Sprite;

/* ===== Structure Personnage ===== */

typedef struct {
	Sprite sprite;           /* Sprite actuel */
	Sprite effect;           /* Effet d'attaque (s3/s5) */
	SDL_Rect posscreen;      /* Position à l'écran */
	SDL_Rect effectPos;      /* Position de l'effet */

	float scale;             /* Facteur d'échelle */
	int direction;           /* -1=gauche, 0=immobile, 1=droite */
	int facingLeft;          /* 1 si regarde à gauche */
	int ground;              /* Position Y du sol */

	/* Physique */
	float speed;
	float velocityY;
	int onGround;

	/* Animation */
	int animCounter;
	int animSpeed;

	/* État */
	int isTransforming;      /* En cours d'attaque */
	int transformFrame;      /* Frame actuelle de l'attaque */
	int isMovingRight;
	int isMovingLeft;
	int effectFrameCounter;
	int attackDamageDealt;   /* 1 si les dégâts ont été infligés pour cette attaque */

	/* Vies et invulnérabilité */
	int vie;                 /* Points de vie */
	int invincible;          /* 1 si invulnérable */
	int invincibleTimer;     /* Compteur d'invulnérabilité */
} perso;

#define PLAYER_VIE_MAX 3
#define PLAYER_INVINCIBLE_TIME 60 /* frames */

/* ===== Fonctions du personnage ===== */
void init_perso(perso *p);
void update_perso(perso *p);
void render_perso(const perso *p, SDL_Surface *screen);
void free_perso(perso *p);
void trigger_jump(perso *p);
void toggle_state(perso *p);
void set_moving_sprite(perso *p, int direction);

/* ===== Utilitaires Sprite ===== */
SDL_Surface *load_and_scale(const char *path, float scale, int flip);
void free_sprite(Sprite *s);

#endif /* PLAYER_H */