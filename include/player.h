#ifndef FONCTION_H_INCLUDED
#define FONCTION_H_INCLUDED

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_rotozoom.h>

typedef struct {
	SDL_Surface *img;        /* spritesheet du personnage */
	SDL_Surface *imgScaled;  /* spritesheet redimensionné */
	SDL_Rect posscreen;      /* position sur l'ecran */
	SDL_Rect posimg;         /* frame courante dans la spritesheet */
	float scale;             /* facteur d'échelle (0.5 = 50%) */

	int  direction;       /* -1 = gauche, 1 = droite, 0 = immobile */
	int  sens;            /* ligne d'animation (0 idle, 1 gauche, 2 droite) */

	int  ground;          /* y du sol pour ce perso */

	/* Mouvement horizontal */
	float speed;          /* vitesse horizontale courante */

	/* Saut / gravite */
	int   isJump;         /* 1 si on a demande un saut */
	int   onGround;       /* 1 si sur le sol */
	float velocityY;      /* vitesse verticale */
	float gravity;        /* gravite appliquee a chaque frame */
	float jumpForce;      /* impulsion de saut */

	/* Animation */
	int animCounter;      /* compteur pour ralentir l'animation */
	int animSpeed;        /* vitesse d'animation (frames avant changement) */

	/* Etat du personnage */
	int state;            /* 0 = normal (s1), 1 = transformé (s2) */
	int isTransforming;   /* 1 si en cours de transformation (animation s2) */
	int transformFrame;   /* frame actuelle pendant la transformation */
	int spriteWidth;      /* largeur totale du spritesheet */
	int spriteHeight;     /* hauteur totale du spritesheet */
	int nbFrames;         /* nombre de frames horizontales */
	int nbRows;           /* nombre de lignes (directions) */

	/* Effet d'attaque (s3.png) */
	SDL_Surface *effectImg;       /* spritesheet de l'effet */
	SDL_Surface *effectScaled;    /* effet redimensionné */
	SDL_Rect effectPos;           /* position de l'effet sur l'écran */
	SDL_Rect effectFrame;         /* frame courante de l'effet */
	int effectWidth;              /* largeur totale du spritesheet effet */
	int effectHeight;             /* hauteur totale du spritesheet effet */
	int effectNbFrames;           /* nombre de frames de l'effet */
	int effectFrameCounter;       /* frame actuelle de l'effet */
	int effectAnimCounter;        /* compteur pour l'animation de l'effet */

	/* Animation de mouvement */
	int isMovingRight;            /* 1 si en cours de déplacement droite (s4) */
	int isMovingLeft;             /* 1 si en cours de déplacement gauche (s4 flip) */
	int lastDirection;            /* dernière direction pour détecter le changement */
	int facingLeft;               /* 1 si le personnage regarde à gauche */
} perso;

typedef struct {
	SDL_Rect pos;
	SDL_Surface *img;
} image;

typedef struct {
	int score;
	int lives;
	int state; /* 0 = menu, 1 = running, 2 = paused, 3 = game over */
} GameState;


/* Gestion du premier personnage */
void init_perso(perso *p);
void update_perso(perso *p);
void render_perso(const perso *p, SDL_Surface *screen);
void free_perso(perso *p);
/* Gestion du saut (declenchement) */
void trigger_jump(perso *p);
/* Changement d'etat (transformation) */
void toggle_state(perso *p);
/* Changement de sprite selon le mouvement */
void set_moving_sprite(perso *p, int direction);  /* direction: -1=gauche, 0=idle, 1=droite */


/* Gestion des images simples */
int  init_image(image *m, const char *path, int x, int y);
void render_image(const image *A, SDL_Surface *screen);
void free_image(image *A);

/* HUD et etat de jeu */
void init_game_state(GameState *g);
void render_hud(SDL_Surface *screen, const GameState *g);

#endif /* FONCTION_H_INCLUDED */