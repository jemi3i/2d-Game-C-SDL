# sdl2d_game

Petit programme SDL (SDL 1.2) en C qui affiche `assets/background.png` dans une fenêtre, puis quitte via **ESC** ou fermeture de la fenêtre.

## Dépendances

- SDL 1.2 (headers + lib)
- SDL_image (support PNG)

Sur Debian/Ubuntu (noms indicatifs) :

```bash
sudo apt-get update
sudo apt-get install -y libsdl1.2-dev libsdl-image1.2-dev
```

## Build

```bash
make
```

## Run

```bash
make run
```

Ou avec un autre fichier image :

```bash
./buikd/game assets/s1.png
```
