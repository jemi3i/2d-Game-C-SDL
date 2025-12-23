#include <stdio.h>
#include <stdlib.h>
#include "player.h"

/* ========================================
 * Utilitaires Sprite
 * ======================================== */

SDL_Surface *load_and_scale(const char *path, float scale, int flip)
{
	SDL_Surface *img = IMG_Load(path);
	if (!img) {
		fprintf(stderr, "Erreur: impossible de charger %s\n", path);
		return NULL;
	}

	SDL_Surface *scaled = zoomSurface(img, scale, scale, SMOOTHING_ON);
	SDL_FreeSurface(img);

	if (!scaled)
		return NULL;

	if (flip) {
		SDL_Surface *flipped = zoomSurface(scaled, -1.0, 1.0, SMOOTHING_ON);
		SDL_FreeSurface(scaled);
		return flipped;
	}

	return scaled;
}

void free_sprite(Sprite *s)
{
	if (!s)
		return;
	if (s->scaled) {
		SDL_FreeSurface(s->scaled);
		s->scaled = NULL;
	}
	if (s->img) {
		SDL_FreeSurface(s->img);
		s->img = NULL;
	}
}

/* Helper: charger un sprite avec ses dimensions */
static void load_sprite(Sprite *s, const char *path, int w, int h, int frames, float scale, int flip)
{
	s->img = NULL;
	s->scaled = load_and_scale(path, scale, flip);
	s->width = w;
	s->height = h;
	s->nbFrames = frames;
	s->frame.x = flip ? (int)(w * scale) - (int)((w / frames) * scale) : 0;
	s->frame.y = 0;
	s->frame.w = (int)((w / frames) * scale);
	s->frame.h = (int)(h * scale);
}

/* Helper: charger sprite et mettre à jour collision */
static void load_player_sprite(perso *p, const char *path, int w, int h, int frames, float scale, int flip)
{
	load_sprite(&p->sprite, path, w, h, frames, scale, flip);
	p->posscreen.w = p->sprite.frame.w;
	p->posscreen.h = p->sprite.frame.h;
}

/* ========================================
 * Initialisation
 * ======================================== */

void init_perso(perso *p)
{
	if (!p)
		return;

	p->scale = SPRITE_SCALE;

	/* Charger sprite idle (s1) */
	load_player_sprite(p, SPRITE_S1_PATH, SPRITE_S1_WIDTH, SPRITE_S1_HEIGHT, 
	                   SPRITE_S1_FRAMES, p->scale, 0);

	/* Position initiale */
	p->posscreen.x = 200;
	p->posscreen.y = GROUND_Y - p->sprite.frame.h;
	p->posscreen.w = p->sprite.frame.w;  /* Largeur du rectangle de collision */
	p->posscreen.h = p->sprite.frame.h;  /* Hauteur du rectangle de collision */
	p->ground = p->posscreen.y;

	/* État initial */
	p->direction = 0;
	p->facingLeft = 0;
	p->speed = 0.0f;
	p->velocityY = 0.0f;
	p->onGround = 1;

	/* Animation */
	p->animCounter = 0;
	p->animSpeed = PLAYER_ANIM_SPEED;

	/* Attaque */
	p->isTransforming = 0;
	p->transformFrame = 0;
	p->isMovingRight = 0;
	p->isMovingLeft = 0;
	p->effectFrameCounter = 0;

	/* Effet désactivé */
	p->effect.img = NULL;
	p->effect.scaled = NULL;

	/* Vies et invulnérabilité */
	p->vie = PLAYER_VIE_MAX;
	p->invincible = 0;
	p->invincibleTimer = 0;
	p->attackDamageDealt = 0;
}

/* ========================================
 * Saut
 * ======================================== */

void trigger_jump(perso *p)
{
	if (!p || !p->onGround)
		return;

	p->onGround = 0;
	p->velocityY = -PLAYER_JUMP_FORCE;
}

/* ========================================
 * Changement de sprite (mouvement)
 * ======================================== */

void set_moving_sprite(perso *p, int direction)
{
	if (!p || p->isTransforming)
		return;

	int newRight = (direction == 1);
	int newLeft = (direction == -1);

	/* Pas de changement nécessaire */
	if (p->isMovingRight == newRight && p->isMovingLeft == newLeft)
		return;

	/* Libérer l'ancien sprite */
	if (p->sprite.scaled) {
		SDL_FreeSurface(p->sprite.scaled);
		p->sprite.scaled = NULL;
	}

	p->isMovingRight = newRight;
	p->isMovingLeft = newLeft;

	/* Mettre à jour la direction du regard */
	if (direction != 0)
		p->facingLeft = (direction == -1);

	int oldHeight = p->sprite.frame.h;

	if (direction == 1) {
		/* Mouvement droite */
		load_player_sprite(p, SPRITE_S4_PATH, SPRITE_S4_WIDTH, SPRITE_S4_HEIGHT,
		                   SPRITE_S4_FRAMES, p->scale, 0);
	} else if (direction == -1) {
		/* Mouvement gauche (flippé) */
		load_player_sprite(p, SPRITE_S4_PATH, SPRITE_S4_WIDTH, SPRITE_S4_HEIGHT,
		                   SPRITE_S4_FRAMES, p->scale, 1);
	} else {
		/* Arrêt */
		load_player_sprite(p, SPRITE_S1_PATH, SPRITE_S1_WIDTH, SPRITE_S1_HEIGHT,
		                   SPRITE_S1_FRAMES, p->scale, p->facingLeft);
	}

	/* Ajuster la position Y */
	p->ground = GROUND_Y - p->sprite.frame.h;
	p->posscreen.y += (oldHeight - p->sprite.frame.h);
	if (p->posscreen.y > p->ground)
		p->posscreen.y = p->ground;

	p->animCounter = 0;
}

/* ========================================
 * Attaque (toggle_state)
 * ======================================== */

void toggle_state(perso *p)
{
	if (!p || p->isTransforming)
		return;

	/* Arrêter le mouvement */
	p->isMovingLeft = 0;
	p->isMovingRight = 0;

	/* Libérer l'ancien sprite */
	if (p->sprite.scaled) {
		SDL_FreeSurface(p->sprite.scaled);
		p->sprite.scaled = NULL;
	}

	/* Charger sprite d'attaque (s2) */
	load_player_sprite(p, SPRITE_S2_PATH, SPRITE_S2_WIDTH, SPRITE_S2_HEIGHT,
	                   SPRITE_S2_FRAMES, p->scale, p->facingLeft);

	p->isTransforming = 1;
	p->transformFrame = 0;
	p->effectFrameCounter = 0;
	p->attackDamageDealt = 0;  /* Réinitialiser le flag de dégâts pour cette nouvelle attaque */

	/* Repositionner au sol */
	p->ground = GROUND_Y - p->sprite.frame.h;
	p->posscreen.y = p->ground;
	p->velocityY = 0.0f;
	p->onGround = 1;

	/* Effet sera chargé à la dernière frame */
	p->effect.scaled = NULL;
}

/* ========================================
 * Retour à l'état normal
 * ======================================== */

static void return_to_normal(perso *p)
{
	if (!p)
		return;

	/* Libérer le sprite d'attaque */
	if (p->sprite.scaled) {
		SDL_FreeSurface(p->sprite.scaled);
		p->sprite.scaled = NULL;
	}

	/* Libérer l'effet */
	if (p->effect.scaled) {
		SDL_FreeSurface(p->effect.scaled);
		p->effect.scaled = NULL;
	}

	/* Charger sprite idle */
	load_player_sprite(p, SPRITE_S1_PATH, SPRITE_S1_WIDTH, SPRITE_S1_HEIGHT,
	                   SPRITE_S1_FRAMES, p->scale, p->facingLeft);

	p->isTransforming = 0;
	p->transformFrame = 0;
	p->attackDamageDealt = 0;  /* Réinitialiser pour permettre une nouvelle attaque */

	/* Repositionner au sol */
	p->ground = GROUND_Y - p->sprite.frame.h;
	p->posscreen.y = p->ground;
	p->velocityY = 0.0f;
	p->onGround = 1;
	p->animCounter = 0;
}

/* ========================================
 * Animation
 * ======================================== */

static void animate_perso(perso *p)
{
	if (!p || !p->sprite.scaled)
		return;

	/* Pas d'animation pendant le mouvement (frame statique) */
	if (p->isMovingRight || p->isMovingLeft)
		return;

	p->animCounter++;
	if (p->animCounter < p->animSpeed)
		return;

	p->animCounter = 0;

	int maxX = (int)(p->sprite.width * p->scale) - p->sprite.frame.w;

	/* Animation selon direction */
	if (p->facingLeft && p->isTransforming) {
		p->sprite.frame.x -= p->sprite.frame.w;
		if (p->sprite.frame.x < 0)
			p->sprite.frame.x = 0;
	} else {
		p->sprite.frame.x += p->sprite.frame.w;
		if (p->sprite.frame.x > maxX) {
			if (p->isTransforming)
				p->sprite.frame.x = maxX;  /* Rester à la dernière frame */
			else
				p->sprite.frame.x = 0;     /* Boucler l'animation */
		}
	}

	/* Gestion de l'attaque */
	if (p->isTransforming) {
		p->transformFrame++;

		/* Charger l'effet à la dernière frame */
		if (p->transformFrame == p->sprite.nbFrames - 1 && !p->effect.scaled) {
			const char *effectPath = p->facingLeft ? SPRITE_S5_PATH : SPRITE_S3_PATH;
			int effectW = p->facingLeft ? SPRITE_S5_WIDTH : SPRITE_S3_WIDTH;
			int effectH = p->facingLeft ? SPRITE_S5_HEIGHT : SPRITE_S3_HEIGHT;

			p->effect.scaled = load_and_scale(effectPath, p->scale, 0);
			p->effect.frame.w = (int)(effectW * p->scale);
			p->effect.frame.h = (int)(effectH * p->scale);
			p->effectFrameCounter = 0;
		}

		/* Afficher l'effet */
		if (p->effect.scaled) {
			p->effectFrameCounter++;

			int overlap = 20;
			if (p->facingLeft) {
				p->effectPos.x = p->posscreen.x - p->effect.frame.w + overlap;
			} else {
				p->effectPos.x = p->posscreen.x + p->sprite.frame.w - overlap;
			}
			p->effectPos.y = p->posscreen.y - (p->effect.frame.h - p->sprite.frame.h) / 2;

			if (p->effectFrameCounter >= EFFECT_DURATION) {
				return_to_normal(p);
				return;
			}
		} else if (p->transformFrame >= p->sprite.nbFrames) {
			return_to_normal(p);
		}
	}
}

/* ========================================
 * Mise à jour
 * ======================================== */

void update_perso(perso *p)
{
	if (!p || !p->sprite.scaled)
		return;

	/* Gestion de l'invulnérabilité */
	if (p->invincible) {
		p->invincibleTimer--;
		if (p->invincibleTimer <= 0) {
			p->invincible = 0;
		}
	}

	/* Mouvement horizontal */
	if (p->direction == 1 && p->speed < PLAYER_MAX_SPEED)
		p->speed += PLAYER_ACCEL;
	else if (p->direction == -1 && p->speed > -PLAYER_MAX_SPEED)
		p->speed -= PLAYER_ACCEL;
	else if (p->direction == 0) {
		if (p->speed > 0.1f)
			p->speed -= PLAYER_FRICTION;
		else if (p->speed < -0.1f)
			p->speed += PLAYER_FRICTION;
		else
			p->speed = 0.0f;
	}

	p->posscreen.x += (int)p->speed;

	/* Limites de l'écran */
	if (p->posscreen.x < 0)
		p->posscreen.x = 0;
	if (p->posscreen.x + p->sprite.frame.w > SCREEN_WIDTH)
		p->posscreen.x = SCREEN_WIDTH - p->sprite.frame.w;

	/* Gravité */
	if (!p->isMovingRight && !p->isMovingLeft) {
		p->velocityY += PLAYER_GRAVITY;
		p->posscreen.y += (int)p->velocityY;

		if (p->posscreen.y >= p->ground) {
			p->posscreen.y = p->ground;
			p->velocityY = 0.0f;
			p->onGround = 1;
		}
	}

	animate_perso(p);
}

/* ========================================
 * Rendu
 * ======================================== */

void render_perso(const perso *p, SDL_Surface *screen)
{
	if (!p || !p->sprite.scaled || !screen)
		return;

	SDL_BlitSurface(p->sprite.scaled, (SDL_Rect *)&p->sprite.frame, screen,
	                (SDL_Rect *)&p->posscreen);

	/* Afficher l'effet si en attaque */
	if (p->isTransforming && p->effect.scaled) {
		SDL_BlitSurface(p->effect.scaled, NULL, screen,
		                (SDL_Rect *)&p->effectPos);
	}
}

/* ========================================
 * Libération mémoire
 * ======================================== */

void free_perso(perso *p)
{
	if (!p)
		return;

	if (p->sprite.scaled) {
		SDL_FreeSurface(p->sprite.scaled);
		p->sprite.scaled = NULL;
	}
	if (p->effect.scaled) {
		SDL_FreeSurface(p->effect.scaled);
		p->effect.scaled = NULL;
	}
}






