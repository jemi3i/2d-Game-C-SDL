#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <stdio.h>
#include "config.h"
#include "player.h"
#include "monster.h"
#include "collision.h"
#include <SDL/SDL_ttf.h>

static int die_sdl(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, SDL_GetError());
	return 1;
}

static int die_img(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, IMG_GetError());
	return 1;
}

int main(int argc, char **argv)
{
	const char *background_path = "assets/background.png";
	SDL_Surface *background = NULL;
	SDL_Surface *screen = NULL;
	TTF_Font *font = NULL;
	perso player;
	monster enemy;
	int quit = 0;
	int game_over = 0;

	if (argc >= 2) {
		background_path = argv[1];
	}

		if (SDL_Init(SDL_INIT_VIDEO) < 0) {
			return die_sdl("SDL_Init failed");
		}
		atexit(SDL_Quit);

		if (TTF_Init() < 0) {
			fprintf(stderr, "TTF_Init failed: %s\n", TTF_GetError());
			return 1;
		}
		atexit(TTF_Quit);

		SDL_WM_SetCaption("sdl2d_game", NULL);

		background = IMG_Load(background_path);
		if (!background) {
			return die_img("IMG_Load failed");
		}

		screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_SWSURFACE);
		if (!screen) {
			SDL_FreeSurface(background);
			return die_sdl("SDL_SetVideoMode failed");
		}

		font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 32);
		if (!font) {
			fprintf(stderr, "Impossible de charger la police\n");
			return 1;
		}

		init_perso(&player);
		init_monster(&enemy, 800, 600, 1100);  /* Position X=800, patrouille entre 600 et 1100 */

		while (!quit) {
			SDL_Event e;
			while (SDL_PollEvent(&e)) {
				switch (e.type) {
				case SDL_QUIT:
					quit = 1;
					break;
				case SDL_KEYDOWN:
					if (e.key.keysym.sym == SDLK_ESCAPE) {
						quit = 1;
					} else if (e.key.keysym.sym == SDLK_LEFT) {
						player.direction = -1;
						set_moving_sprite(&player, -1);
					} else if (e.key.keysym.sym == SDLK_RIGHT) {
						player.direction = 1;
						set_moving_sprite(&player, 1);
					} else if (e.key.keysym.sym == SDLK_SPACE || e.key.keysym.sym == SDLK_UP) {
						trigger_jump(&player);
					} else if (e.key.keysym.sym == SDLK_f) {
						toggle_state(&player);
					}
					break;
				case SDL_KEYUP:
					if (e.key.keysym.sym == SDLK_LEFT && player.direction == -1) {
						player.direction = 0;
						set_moving_sprite(&player, 0);
					} else if (e.key.keysym.sym == SDLK_RIGHT && player.direction == 1) {
						player.direction = 0;
						set_moving_sprite(&player, 0);
					}
					break;
				default:
					break;
				}
			}

			/* Mise à jour du personnage */
			update_perso(&player);

			/* Mise à jour du monstre */
			update_monster(&enemy);

		/* Détection de collision joueur/monstre (à chaque frame) */
		if (!game_over) {
			int collision = check_collision(&player.posscreen, &enemy.posscreen);
			int in_attack_range = 0;

			/* Vérifier si le joueur est à portée d'attaque (même sans collision parfaite) */
			if (player.isTransforming) {
				int player_center = player.posscreen.x + player.posscreen.w / 2;
				int monster_center = enemy.posscreen.x + enemy.posscreen.w / 2;
				int distance = abs(player_center - monster_center);
				int attack_range = 150;  /* Portée d'attaque en pixels */
				in_attack_range = (distance <= attack_range);
			}

			if (collision || in_attack_range) {
				if (player.isTransforming && !player.attackDamageDealt) {
					/* Joueur attaque : monstre prend des dégâts (une seule fois par attaque) */
					damage_monster(&enemy, 1);
					player.attackDamageDealt = 1;  /* Marquer que les dégâts ont été infligés */
					/* Vérifier si le monstre est mort */
					if (enemy.vie <= 0) {
						/* Réinitialiser le monstre ou le cacher */
						init_monster(&enemy, 600, 500, 700); /* Réinitialiser à sa position de départ */
						printf("Monstre vaincu ! Il réapparaît.\n");
					}
				} else if (!player.invincible && collision) {
					/* Collision normale : joueur prend des dégâts */
					player.vie--;
					player.invincible = 1;
					player.invincibleTimer = PLAYER_INVINCIBLE_TIME;
					printf("Le joueur a %d vies restantes !\n", player.vie);
					if (player.vie <= 0) {
						game_over = 1;
					}
				}
			}
		}

		/* Rendu */
		SDL_BlitSurface(background, NULL, screen, NULL);
		render_monster(&enemy, screen);

		/* Clignotement du joueur si invincible */
		if (!player.invincible || (player.invincibleTimer / 5) % 2 == 0) {
			render_perso(&player, screen);
		}

		/* Affichage des vies */
		char vie_text[32];
		snprintf(vie_text, sizeof(vie_text), "Vies joueur : %d", player.vie);
		SDL_Color color = {255, 255, 255, 0};
		SDL_Surface *vie_surf = TTF_RenderText_Blended(font, vie_text, color);
		if (vie_surf) {
			SDL_Rect dst = {20, 20, 0, 0};
			SDL_BlitSurface(vie_surf, NULL, screen, &dst);
			SDL_FreeSurface(vie_surf);
		}

		/* Affichage des vies du monstre */
		char vie_monster_text[32];
		snprintf(vie_monster_text, sizeof(vie_monster_text), "Vies monstre : %d", enemy.vie);
		SDL_Surface *vie_monster_surf = TTF_RenderText_Blended(font, vie_monster_text, color);
		if (vie_monster_surf) {
			SDL_Rect dst_monster = {20, 50, 0, 0};
			SDL_BlitSurface(vie_monster_surf, NULL, screen, &dst_monster);
			SDL_FreeSurface(vie_monster_surf);
		}

		if (game_over) {
			SDL_Color redc = {255, 0, 0, 0};
			SDL_Surface *over_surf = TTF_RenderText_Blended(font, "GAME OVER", redc);
			if (over_surf) {
				SDL_Rect dst = {SCREEN_WIDTH/2 - over_surf->w/2, SCREEN_HEIGHT/2 - over_surf->h/2, 0, 0};
				SDL_BlitSurface(over_surf, NULL, screen, &dst);
				SDL_FreeSurface(over_surf);
			}
		}

		SDL_Flip(screen);

		SDL_Delay(16);
	}

	free_perso(&player);
	free_monster(&enemy);
	SDL_FreeSurface(background);
	TTF_CloseFont(font);
	return 0;
}