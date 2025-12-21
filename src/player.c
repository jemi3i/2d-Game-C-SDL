#include <stdio.h>
#include <stdlib.h>
#include "player.h"




void init_perso(perso *p)
{
	if (!p)
		return;

	p->img = IMG_Load("assets/s1.png");
	if (p->img == NULL) {
		fprintf(stderr, "Erreur: impossible de charger assets/s1.png\n");
		return;
	}

	/* Redimensionner le spritesheet à 50% */
	p->scale = 0.5f;
	p->imgScaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
	if (p->imgScaled == NULL) {
		fprintf(stderr, "Erreur: impossible de redimensionner le spritesheet\n");
		p->imgScaled = p->img;  /* fallback */
		p->scale = 1.0f;
	}

	/* Dimensions adaptées à l'échelle */
	p->posimg.x = 0;
	p->posimg.y = 0;
	p->posimg.w = (int)((624 / 3) * p->scale);
	p->posimg.h = (int)(340 * p->scale);

	p->posscreen.x = 200;
	p->posscreen.y = 480 - p->posimg.h;  /* Position au sol */
	p->ground      = 480 - p->posimg.h;

	p->direction = 0;
	p->sens      = 0;
	p->speed     = 0.0f;

	p->isJump    = 0;
	p->onGround  = 1;
	p->velocityY = 0.0f;
	p->gravity   = 0.8f;
	p->jumpForce = 15.0f;

	p->animCounter = 0;
	p->animSpeed   = 8;  /* Change de frame toutes les 8 frames (~8 FPS d'animation) */

	/* Etat initial */
	p->state = 0;
	p->isTransforming = 0;
	p->transformFrame = 0;
	p->spriteWidth = 624;
	p->spriteHeight = 340;
	p->nbFrames = 3;
	p->nbRows = 1;  /* s1.png n'a qu'une ligne */

	/* Effet initialement désactivé */
	p->effectImg = NULL;
	p->effectScaled = NULL;
	p->effectWidth = 1645;
	p->effectHeight = 752;
	p->effectNbFrames = 1;  /* Image statique, pas de frames */
	p->effectFrameCounter = 0;
	p->effectAnimCounter = 0;

	/* Animation de mouvement */
	p->isMovingRight = 0;
	p->isMovingLeft = 0;
	p->lastDirection = 0;
	p->facingLeft = 0;  /* Commence en regardant à droite */
}


void trigger_jump(perso *p)
{
	if (!p)
		return;

	if (p->onGround) {
		p->isJump   = 1;
		p->onGround = 0;
		p->velocityY = -p->jumpForce;
	}
}

void set_moving_sprite(perso *p, int direction)
{
	if (!p)
		return;

	/* Ne pas changer si en transformation */
	if (p->isTransforming)
		return;

	/* Déterminer le nouvel état */
	int newMovingRight = (direction == 1) ? 1 : 0;
	int newMovingLeft = (direction == -1) ? 1 : 0;

	/* Ne rien faire si l'état est déjà correct */
	if (p->isMovingRight == newMovingRight && p->isMovingLeft == newMovingLeft)
		return;

	/* Libérer les anciennes surfaces */
	if (p->imgScaled && p->imgScaled != p->img) {
		SDL_FreeSurface(p->imgScaled);
		p->imgScaled = NULL;
	}
	if (p->img) {
		SDL_FreeSurface(p->img);
		p->img = NULL;
	}

	p->isMovingRight = newMovingRight;
	p->isMovingLeft = newMovingLeft;

	/* Mettre à jour la direction du regard */
	if (direction == 1) {
		p->facingLeft = 0;
	} else if (direction == -1) {
		p->facingLeft = 1;
	}
	/* direction == 0 garde la direction précédente */

	if (direction == 1) {
		/* Charger s4.png pour le mouvement droite - première frame seulement */
		p->img = IMG_Load("assets/s4.png");
		p->spriteWidth = 1360;
		p->spriteHeight = 312;
		p->nbFrames = 5;

		if (p->img == NULL) {
			fprintf(stderr, "Erreur: impossible de charger le sprite\n");
			return;
		}

		/* Redimensionner normalement */
		p->imgScaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
	} else if (direction == -1) {
		/* Charger s4.png pour le mouvement gauche - flip horizontal */
		p->img = IMG_Load("assets/s4.png");
		p->spriteWidth = 1360;
		p->spriteHeight = 312;
		p->nbFrames = 5;

		if (p->img == NULL) {
			fprintf(stderr, "Erreur: impossible de charger le sprite\n");
			return;
		}

		/* Redimensionner avec flip horizontal (scale X négatif) */
		SDL_Surface *scaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
		if (scaled) {
			/* Flip horizontal */
			p->imgScaled = zoomSurface(scaled, -1.0, 1.0, SMOOTHING_ON);
			SDL_FreeSurface(scaled);
		}
	} else {
		/* Charger s1.png pour idle (624x340, 3 frames) */
		p->img = IMG_Load("assets/s1.png");
		p->spriteWidth = 624;
		p->spriteHeight = 340;
		p->nbFrames = 3;

		if (p->img == NULL) {
			fprintf(stderr, "Erreur: impossible de charger le sprite\n");
			return;
		}

		/* Redimensionner - flip si regarde à gauche */
		if (p->facingLeft) {
			SDL_Surface *scaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
			if (scaled) {
				p->imgScaled = zoomSurface(scaled, -1.0, 1.0, SMOOTHING_ON);
				SDL_FreeSurface(scaled);
			}
		} else {
			p->imgScaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
		}
	}

	if (p->imgScaled == NULL) {
		p->imgScaled = p->img;
	}

	/* Mettre à jour les dimensions */
	p->posimg.y = 0;
	p->posimg.w = (int)((p->spriteWidth / p->nbFrames) * p->scale);
	int oldHeight = p->posimg.h;
	p->posimg.h = (int)(p->spriteHeight * p->scale);

	/* Définir la frame de départ */
	if (direction == -1) {
		/* Mouvement gauche: dernière frame du sprite flippé (statique) */
		p->posimg.x = (int)(p->spriteWidth * p->scale) - p->posimg.w;
	} else if (direction == 0 && p->facingLeft) {
		/* Idle regardant à gauche: dernière frame du sprite flippé */
		p->posimg.x = (int)(p->spriteWidth * p->scale) - p->posimg.w;
	} else {
		/* Mouvement droite, idle regardant à droite: première frame */
		p->posimg.x = 0;
	}

	/* Réinitialiser l'animation */
	p->animCounter = 0;

	/* Mettre à jour le ground mais garder la position Y actuelle */
	p->ground = 480 - p->posimg.h;
	
	/* Ajuster la position Y pour compenser le changement de hauteur du sprite */
	/* Le personnage garde sa position relative (pieds au même endroit) */
	p->posscreen.y += (oldHeight - p->posimg.h);
	
	/* S'assurer qu'on ne dépasse pas le sol */
	if (p->posscreen.y > p->ground) {
		p->posscreen.y = p->ground;
	}
}

void toggle_state(perso *p)
{
	if (!p)
		return;

	/* Ne pas déclencher si déjà en transformation */
	if (p->isTransforming)
		return;

	/* Arrêter le mouvement pendant l'attaque */
	p->isMovingLeft = 0;
	p->isMovingRight = 0;

	/* Libérer les anciennes surfaces */
	if (p->imgScaled && p->imgScaled != p->img) {
		SDL_FreeSurface(p->imgScaled);
		p->imgScaled = NULL;
	}
	if (p->img) {
		SDL_FreeSurface(p->img);
		p->img = NULL;
	}

	/* Passer à l'état transformé (s2) */
	p->state = 1;
	p->isTransforming = 1;
	p->transformFrame = 0;

	/* Charger s2.png */
	p->img = IMG_Load("assets/s2.png");
	p->spriteWidth = 1814;
	p->spriteHeight = 312;
	p->nbFrames = 8;
	p->nbRows = 1;

	if (p->img == NULL) {
		fprintf(stderr, "Erreur: impossible de charger le sprite\n");
		return;
	}

	/* Redimensionner - flip si regarde à gauche */
	if (p->facingLeft) {
		SDL_Surface *scaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
		if (scaled) {
			p->imgScaled = zoomSurface(scaled, -1.0, 1.0, SMOOTHING_ON);
			SDL_FreeSurface(scaled);
		}
		if (p->imgScaled == NULL) {
			p->imgScaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
		}
	} else {
		p->imgScaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
	}
	if (p->imgScaled == NULL) {
		p->imgScaled = p->img;
	}

	/* Mettre à jour les dimensions */
	p->posimg.y = 0;
	p->posimg.w = (int)((p->spriteWidth / p->nbFrames) * p->scale);
	p->posimg.h = (int)(p->spriteHeight * p->scale);

	/* Position de départ de l'animation */
	if (p->facingLeft) {
		/* Sprite flippé: commencer à droite (dernière frame visuellement) */
		p->posimg.x = (int)(p->spriteWidth * p->scale) - p->posimg.w;
	} else {
		p->posimg.x = 0;
	};

	/* Réinitialiser l'animation */
	p->animCounter = 0;
	p->sens = 0;

	/* Repositionner au sol */
	p->ground = 480 - p->posimg.h;
	p->posscreen.y = p->ground;
	p->velocityY = 0.0f;
	p->onGround = 1;
	p->isJump = 0;

	/* L'effet s3 sera chargé à la dernière frame de s2 */
	p->effectImg = NULL;
	p->effectScaled = NULL;
	p->effectFrameCounter = 0;
	p->effectAnimCounter = 0;
}

/* Fonction interne pour revenir à l'état normal */
static void return_to_normal(perso *p)
{
	if (!p)
		return;

	/* Libérer les surfaces de s2 */
	if (p->imgScaled && p->imgScaled != p->img) {
		SDL_FreeSurface(p->imgScaled);
		p->imgScaled = NULL;
	}
	if (p->img) {
		SDL_FreeSurface(p->img);
		p->img = NULL;
	}

	/* Libérer l'effet s3 */
	if (p->effectScaled && p->effectScaled != p->effectImg) {
		SDL_FreeSurface(p->effectScaled);
		p->effectScaled = NULL;
	}
	if (p->effectImg) {
		SDL_FreeSurface(p->effectImg);
		p->effectImg = NULL;
	}

	/* Revenir à s1 */
	p->state = 0;
	p->isTransforming = 0;
	p->transformFrame = 0;

	/* Charger s1.png */
	p->img = IMG_Load("assets/s1.png");
	p->spriteWidth = 624;
	p->spriteHeight = 340;
	p->nbFrames = 3;
	p->nbRows = 1;

	if (p->img == NULL) {
		fprintf(stderr, "Erreur: impossible de charger le sprite\n");
		return;
	}

	/* Redimensionner - flip si regarde à gauche */
	if (p->facingLeft) {
		SDL_Surface *scaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
		if (scaled) {
			p->imgScaled = zoomSurface(scaled, -1.0, 1.0, SMOOTHING_ON);
			SDL_FreeSurface(scaled);
		}
	} else {
		p->imgScaled = zoomSurface(p->img, p->scale, p->scale, SMOOTHING_ON);
	}
	if (p->imgScaled == NULL) {
		p->imgScaled = p->img;
	}

	/* Mettre à jour les dimensions */
	p->posimg.y = 0;
	p->posimg.w = (int)((p->spriteWidth / p->nbFrames) * p->scale);
	p->posimg.h = (int)(p->spriteHeight * p->scale);

	/* Position de départ: dernière frame si flippé */
	if (p->facingLeft) {
		p->posimg.x = (int)(p->spriteWidth * p->scale) - p->posimg.w;
	} else {
		p->posimg.x = 0;
	}

	/* Réinitialiser l'animation */
	p->animCounter = 0;

	/* Repositionner au sol */
	p->ground = 480 - p->posimg.h;
	p->posscreen.y = p->ground;
	p->velocityY = 0.0f;
	p->onGround = 1;
	p->isJump = 0;
}

static void animate_perso(perso *p)
{
	if (!p || !p->imgScaled)
		return;

	/* Si en mouvement droite (s4), garder la première frame - pas d'animation */
	if (p->isMovingRight) {
		p->posimg.x = 0;
		p->posimg.y = 0;
		return;
	}

	/* Si en mouvement gauche (s4 flippé), garder la dernière frame - pas d'animation */
	if (p->isMovingLeft) {
		/* Pour l'image flippée, on garde la position calculée dans set_moving_sprite */
		p->posimg.y = 0;
		return;
	}

	/* Si plusieurs lignes, utiliser sens pour la direction, sinon rester sur ligne 0 */
	if (p->nbRows > 1) {
		p->posimg.y = (int)(p->sens * (p->spriteHeight / p->nbRows) * p->scale);
	} else {
		p->posimg.y = 0;
	}

	/* Incrementer le compteur et changer de frame seulement quand il atteint animSpeed */
	p->animCounter++;
	if (p->animCounter >= p->animSpeed) {
		p->animCounter = 0;
		
		/* Animer selon la direction */
		if (p->facingLeft && p->isTransforming) {
			/* Sprite flippé: animer de droite à gauche */
			p->posimg.x -= p->posimg.w;
			if (p->posimg.x < 0) {
				p->posimg.x = 0;
			}
		} else {
			/* Sprite normal: animer de gauche à droite */
			p->posimg.x += p->posimg.w;
			/* Boucler seulement si pas en transformation */
			if (p->posimg.x >= (int)(p->spriteWidth * p->scale) && !p->isTransforming) {
				p->posimg.x = 0;
			}
		}

		/* Si en transformation, compter les frames */
		if (p->isTransforming) {
			p->transformFrame++;

			/* À la dernière frame de s2, charger et afficher l'effet */
			if (p->transformFrame == p->nbFrames - 1 && p->effectImg == NULL) {
				if (p->facingLeft) {
					/* Attaque gauche: s5.png */
					p->effectImg = IMG_Load("assets/s5.png");
					p->effectWidth = 1224;
					p->effectHeight = 496;
				} else {
					/* Attaque droite: s3.png */
					p->effectImg = IMG_Load("assets/s3.png");
					p->effectWidth = 1645;
					p->effectHeight = 752;
				}
				if (p->effectImg != NULL) {
					p->effectScaled = zoomSurface(p->effectImg, p->scale, p->scale, SMOOTHING_ON);
					if (p->effectScaled == NULL) {
						p->effectScaled = p->effectImg;
					}

					/* Image statique - utiliser toute l'image */
					p->effectFrame.x = 0;
					p->effectFrame.y = 0;
					p->effectFrame.w = (int)(p->effectWidth * p->scale);
					p->effectFrame.h = (int)(p->effectHeight * p->scale);

					/* Positionner l'effet selon la direction */
					int overlap = 20;
					if (p->facingLeft) {
						/* Effet à gauche du joueur */
						p->effectPos.x = p->posscreen.x - p->effectFrame.w + overlap;
					} else {
						/* Effet à droite du joueur */
						p->effectPos.x = p->posscreen.x + p->posimg.w - overlap;
					}
					p->effectPos.y = p->posscreen.y - (p->effectFrame.h - p->posimg.h) / 2;

					p->effectFrameCounter = 0;
				}
			}

			/* Afficher l'effet pendant quelques frames puis revenir à l'état normal */
			if (p->effectScaled) {
				p->effectFrameCounter++;
				/* Mettre à jour la position de l'effet (suivre le joueur) */
				int overlap = 20;
				if (p->facingLeft) {
					p->effectPos.x = p->posscreen.x - p->effectFrame.w + overlap;
				} else {
					p->effectPos.x = p->posscreen.x + p->posimg.w - overlap;
				}
				p->effectPos.y = p->posscreen.y - (p->effectFrame.h - p->posimg.h) / 2;

				/* Afficher l'effet pendant 5 frames puis revenir à l'état normal */
				if (p->effectFrameCounter >= 5) {
					return_to_normal(p);
					return;
				}
			} else {
				/* Pas d'effet, continuer normalement jusqu'à la fin de s2 */
				if (p->transformFrame >= p->nbFrames) {
					return_to_normal(p);
					return;
				}
			}
		}

		/* Boucler l'animation (pour sprites non-flippés) */
		if (!p->facingLeft) {
			if (p->posimg.x >= (int)(p->spriteWidth * p->scale) - p->posimg.w) {
				p->posimg.x = 0;
			}
		}
	}
}

void update_perso(perso *p)
{
	if (!p || !p->imgScaled)
		return;

	/* Mouvement horizontal avec acceleration simple */
	if (p->direction == 1 && p->speed < 7.0f) {
		p->speed += 0.5f;
	} else if (p->direction == -1 && p->speed > -7.0f) {
		p->speed -= 0.5f;
	} else if (p->direction == 0) {
		/* friction */
		if (p->speed > 0.1f)
			p->speed -= 0.3f;
		else if (p->speed < -0.1f)
			p->speed += 0.3f;
		else
			p->speed = 0.0f;
	}

	p->posscreen.x += (int)p->speed;

	/* Limites de l'ecran */
	if (p->posscreen.x < 0)
		p->posscreen.x = 0;
	if (p->posscreen.x + p->posimg.w > 1200)
		p->posscreen.x = 1200 - p->posimg.w;

	/* Gravite / saut - seulement si pas en mouvement droite ou gauche */
	if (!p->isMovingRight && !p->isMovingLeft) {
		p->velocityY += p->gravity;
		p->posscreen.y += (int)p->velocityY;

		if (p->posscreen.y >= p->ground) {
			p->posscreen.y = p->ground;
			p->velocityY   = 0.0f;
			p->onGround    = 1;
			p->isJump      = 0;
		}
	}

	animate_perso(p);
}

void render_perso(const perso *p, SDL_Surface *screen)
{
	if (!p || !p->imgScaled || !screen)
		return;

	SDL_BlitSurface(p->imgScaled, (SDL_Rect *)&p->posimg, screen,
					(SDL_Rect *)&p->posscreen);

	/* Afficher l'effet s3 si en transformation */
	if (p->isTransforming && p->effectScaled) {
		SDL_BlitSurface(p->effectScaled, NULL, screen,
						(SDL_Rect *)&p->effectPos);
	}
}

void free_perso(perso *p)
{
	if (!p)
		return;

	if (p->imgScaled && p->imgScaled != p->img) {
		SDL_FreeSurface(p->imgScaled);
		p->imgScaled = NULL;
	}
	if (p->img) {
		SDL_FreeSurface(p->img);
		p->img = NULL;
	}

	/* Libérer l'effet */
	if (p->effectScaled && p->effectScaled != p->effectImg) {
		SDL_FreeSurface(p->effectScaled);
		p->effectScaled = NULL;
	}
	if (p->effectImg) {
		SDL_FreeSurface(p->effectImg);
		p->effectImg = NULL;
	}
}

/*
 * Gestion du second personnage (meme logique)
 */







/*
 * Gestion des images simples
 */

int init_image(image *m, const char *path, int x, int y)
{
	if (!m || !path)
		return 0;

	m->img = IMG_Load(path);
	if (m->img == NULL) {
		fprintf(stderr, "Erreur: impossible de charger %s\n", path);
		return 0;
	}

	m->pos.x = x;
	m->pos.y = y;
	return 1;
}

void render_image(const image *A, SDL_Surface *screen)
{
	if (!A || !A->img || !screen)
		return;

	SDL_BlitSurface(A->img, NULL, screen, (SDL_Rect *)&A->pos);
}

void free_image(image *A)
{
	if (!A)
		return;

	if (A->img) {
		SDL_FreeSurface(A->img);
		A->img = NULL;
	}
}

/*
 * Etat de jeu et HUD (version minimale sans texte SDL_ttf)
 */

void init_game_state(GameState *g)
{
	if (!g)
		return;

	g->score = 0;
	g->lives = 3;
	g->state = 1; /* directement en mode jeu pour l'instant */
}

void render_hud(SDL_Surface *screen, const GameState *g)
{
	(void)g;

	if (!screen)
		return;

	/* HUD minimal: on pourrait dessiner un bandeau en haut, mais sans SDL_ttf
	   on se limite pour l'instant a la logique interne (score/vies dans GameState).
	   Tu pourras rajouter du texte plus tard avec SDL_ttf. */
}






