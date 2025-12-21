#include <stdio.h>
#include <stdlib.h>
#include "monster.h"

void init_monster(monster *m, int x, int patrolL, int patrolR)
{
	if (!m)
		return;

	m->img = IMG_Load("assets/monster.png");
	if (m->img == NULL) {
		fprintf(stderr, "Erreur: impossible de charger assets/monster.png\n");
		return;
	}

	/* Redimensionner à 50% */
	m->scale = 0.5f;
	
	/* Le monstre commence vers la gauche - le sprite original regarde à droite, donc flipper */
	SDL_Surface *scaled = zoomSurface(m->img, m->scale, m->scale, SMOOTHING_ON);
	if (scaled) {
		m->imgScaled = scaled;  /* Garder le sprite original d'abord */
	} else {
		m->imgScaled = m->img;
		m->scale = 1.0f;
	}

	/* Dimensions du spritesheet */
	m->spriteWidth = 2268;
	m->spriteHeight = 284;
	m->nbFrames = 10;

	/* Dimensions d'une frame (après scale) */
	m->posimg.x = 0;  /* Première frame */
	m->posimg.y = 0;
	m->posimg.w = (int)((m->spriteWidth / m->nbFrames) * m->scale);
	m->posimg.h = (int)(m->spriteHeight * m->scale);

	/* Position à l'écran */
	m->ground = 480 - m->posimg.h;
	m->posscreen.x = x;
	m->posscreen.y = m->ground;

	/* Patrouille */
	m->patrolLeft = patrolL;
	m->patrolRight = patrolR;
	m->direction = 1;  /* Commence vers la droite */
	m->facingLeft = 0;
	m->speed = 2.0f;

	/* Animation */
	m->animCounter = 0;
	m->animSpeed = 6;
}

void update_monster(monster *m)
{
	if (!m || !m->imgScaled)
		return;

	/* Déplacement automatique (patrouille) */
	m->posscreen.x += (int)(m->direction * m->speed);

	/* Inverser la direction aux limites */
	if (m->posscreen.x <= m->patrolLeft && m->direction == -1) {
		m->posscreen.x = m->patrolLeft;
		m->direction = 1;
		m->facingLeft = 0;
		
		/* Sprite normal pour regarder à droite */
		if (m->imgScaled && m->imgScaled != m->img) {
			SDL_FreeSurface(m->imgScaled);
		}
		m->imgScaled = zoomSurface(m->img, m->scale, m->scale, SMOOTHING_ON);
		m->posimg.x = 0;  /* Première frame */
	}
	else if (m->posscreen.x + m->posimg.w >= m->patrolRight && m->direction == 1) {
		m->posscreen.x = m->patrolRight - m->posimg.w;
		m->direction = -1;
		m->facingLeft = 1;
		
		/* Flipper le sprite pour regarder à gauche */
		if (m->imgScaled && m->imgScaled != m->img) {
			SDL_FreeSurface(m->imgScaled);
		}
		SDL_Surface *scaled = zoomSurface(m->img, m->scale, m->scale, SMOOTHING_ON);
		if (scaled) {
			m->imgScaled = zoomSurface(scaled, -1.0, 1.0, SMOOTHING_ON);
			SDL_FreeSurface(scaled);
		}
		m->posimg.x = (int)(m->spriteWidth * m->scale) - m->posimg.w;  /* Dernière frame */
	}

	/* Animation */
	m->animCounter++;
	if (m->animCounter >= m->animSpeed) {
		m->animCounter = 0;
		
		int maxX = (int)(m->spriteWidth * m->scale) - m->posimg.w;
		
		if (m->facingLeft) {
			/* Sprite flippé: animer de droite à gauche */
			m->posimg.x -= m->posimg.w;
			if (m->posimg.x < 0) {
				m->posimg.x = maxX;
			}
		} else {
			/* Sprite normal: animer de gauche à droite */
			m->posimg.x += m->posimg.w;
			if (m->posimg.x > maxX) {
				m->posimg.x = 0;
			}
		}
	}
}

void render_monster(const monster *m, SDL_Surface *screen)
{
	if (!m || !m->imgScaled || !screen)
		return;

	SDL_BlitSurface(m->imgScaled, (SDL_Rect *)&m->posimg, screen,
					(SDL_Rect *)&m->posscreen);
}

void free_monster(monster *m)
{
	if (!m)
		return;

	if (m->imgScaled && m->imgScaled != m->img) {
		SDL_FreeSurface(m->imgScaled);
		m->imgScaled = NULL;
	}
	if (m->img) {
		SDL_FreeSurface(m->img);
		m->img = NULL;
	}
}
