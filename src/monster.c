#include <stdio.h>
#include "monster.h"

/* Helper: charger le sprite du monstre */
static void load_monster_sprite(monster *m, int flip)
{
	if (m->sprite.scaled) {
		SDL_FreeSurface(m->sprite.scaled);
		m->sprite.scaled = NULL;
	}

	m->sprite.scaled = load_and_scale(MONSTER_PATH, m->scale, flip);
	m->sprite.width = MONSTER_WIDTH;
	m->sprite.height = MONSTER_HEIGHT;
	m->sprite.nbFrames = MONSTER_FRAMES;
	m->sprite.frame.y = 0;
	m->sprite.frame.w = (int)((MONSTER_WIDTH / MONSTER_FRAMES) * m->scale);
	m->sprite.frame.h = (int)(MONSTER_HEIGHT * m->scale);
	m->sprite.frame.x = flip ? (int)(MONSTER_WIDTH * m->scale) - m->sprite.frame.w : 0;
	
	/* Mettre à jour les dimensions de collision */
	m->posscreen.w = m->sprite.frame.w;
	m->posscreen.h = m->sprite.frame.h;
}

void init_monster(monster *m, int x, int patrolL, int patrolR)
{
	if (!m)
		return;

	m->scale = SPRITE_SCALE;
	m->sprite.img = NULL;
	m->sprite.scaled = NULL;

	/* Charger le sprite (regarde à droite par défaut) */
	load_monster_sprite(m, 0);

	/* Position */
	m->ground = GROUND_Y - m->sprite.frame.h;
	m->posscreen.x = x;
	m->posscreen.y = m->ground;
	m->posscreen.w = m->sprite.frame.w;  /* Largeur du rectangle de collision */
	m->posscreen.h = m->sprite.frame.h;  /* Hauteur du rectangle de collision */

	/* Patrouille */
	m->patrolLeft = patrolL;
	m->patrolRight = patrolR;
	m->direction = 1;  /* Commence vers la droite */
	m->facingLeft = 0;
	m->speed = MONSTER_SPEED;

	/* Animation */
	m->animCounter = 0;
	m->animSpeed = MONSTER_ANIM_SPEED;

	/* Vies */
	m->vie = MONSTER_VIE_MAX;
}

void update_monster(monster *m)
{
	if (!m || !m->sprite.scaled)
		return;

	/* Déplacement */
	m->posscreen.x += (int)(m->direction * m->speed);

	/* Inverser aux limites */
	if (m->posscreen.x <= m->patrolLeft && m->direction == -1) {
		m->posscreen.x = m->patrolLeft;
		m->direction = 1;
		m->facingLeft = 0;
		load_monster_sprite(m, 0);
	}
	else if (m->posscreen.x + m->sprite.frame.w >= m->patrolRight && m->direction == 1) {
		m->posscreen.x = m->patrolRight - m->sprite.frame.w;
		m->direction = -1;
		m->facingLeft = 1;
		load_monster_sprite(m, 1);
	}

	/* Animation */
	m->animCounter++;
	if (m->animCounter >= m->animSpeed) {
		m->animCounter = 0;

		int maxX = (int)(m->sprite.width * m->scale) - m->sprite.frame.w;

		if (m->facingLeft) {
			m->sprite.frame.x -= m->sprite.frame.w;
			if (m->sprite.frame.x < 0)
				m->sprite.frame.x = maxX;
		} else {
			m->sprite.frame.x += m->sprite.frame.w;
			if (m->sprite.frame.x > maxX)
				m->sprite.frame.x = 0;
		}
	}
}

void render_monster(const monster *m, SDL_Surface *screen)
{
	if (!m || !m->sprite.scaled || !screen)
		return;

	SDL_BlitSurface(m->sprite.scaled, (SDL_Rect *)&m->sprite.frame, screen,
	                (SDL_Rect *)&m->posscreen);
}

void free_monster(monster *m)
{
	if (!m)
		return;

	if (m->sprite.scaled) {
		SDL_FreeSurface(m->sprite.scaled);
		m->sprite.scaled = NULL;
	}
}

void damage_monster(monster *m, int damage)
{
	if (!m || m->vie <= 0) return;
	m->vie -= damage;
	if (m->vie < 0) m->vie = 0;
	printf("Monstre a %d vies restantes !\n", m->vie);
}
