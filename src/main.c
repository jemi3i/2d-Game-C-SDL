#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

#include <stdio.h>
#include "player.h"
#include "monster.h"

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
	if (argc >= 2) {
		background_path = argv[1];
	}

	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		return die_sdl("SDL_Init failed");
	}
	atexit(SDL_Quit);

	SDL_WM_SetCaption("sdl2d_game", NULL);

	SDL_Surface *background = IMG_Load(background_path);
	if (!background) {
		return die_img("IMG_Load failed");
	}

	SDL_Surface *screen = SDL_SetVideoMode(1200, 600, 32, SDL_SWSURFACE);
	if (!screen) {
		SDL_FreeSurface(background);
		return die_sdl("SDL_SetVideoMode failed");
	}

	/* Initialisation du personnage */
	perso player;
	init_perso(&player);

	/* Initialisation du monstre */
	monster enemy;
	init_monster(&enemy, 800, 600, 1100);  /* Position X=800, patrouille entre 600 et 1100 */

	int quit = 0;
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
					player.sens = 1;
					set_moving_sprite(&player, -1);  /* Charger s4.png flippé */
				} else if (e.key.keysym.sym == SDLK_RIGHT) {
					player.direction = 1;
					player.sens = 2;
					set_moving_sprite(&player, 1);  /* Charger s4.png */
				} else if (e.key.keysym.sym == SDLK_SPACE || e.key.keysym.sym == SDLK_UP) {
					trigger_jump(&player);
				} else if (e.key.keysym.sym == SDLK_f) {
					toggle_state(&player);
				}
				break;
			case SDL_KEYUP:
				if (e.key.keysym.sym == SDLK_LEFT && player.direction == -1) {
					player.direction = 0;
					player.sens = 0;
					set_moving_sprite(&player, 0);  /* Revenir à s1.png */
				} else if (e.key.keysym.sym == SDLK_RIGHT && player.direction == 1) {
					player.direction = 0;
					player.sens = 0;
					set_moving_sprite(&player, 0);  /* Revenir à s1.png */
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

		/* Rendu */
		SDL_BlitSurface(background, NULL, screen, NULL);
		render_monster(&enemy, screen);
		render_perso(&player, screen);
		SDL_Flip(screen);

		SDL_Delay(16);
	}

	free_perso(&player);
	free_monster(&enemy);
	SDL_FreeSurface(background);
	return 0;
}
