#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

#include <stdio.h>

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

	int w = background->w;
	int h = background->h;
	SDL_Surface *screen = SDL_SetVideoMode(w, h, 32, SDL_SWSURFACE);
	if (!screen) {
		w = 800;
		h = 600;
		screen = SDL_SetVideoMode(w, h, 32, SDL_SWSURFACE);
		if (!screen) {
			SDL_FreeSurface(background);
			return die_sdl("SDL_SetVideoMode failed");
		}
	}

	SDL_BlitSurface(background, NULL, screen, NULL);
	SDL_Flip(screen);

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
				}
				break;
			default:
				break;
			}
		}
		SDL_Delay(16);
	}

	SDL_FreeSurface(background);
	return 0;
}
