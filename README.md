*This project has been created as part of the 42 curriculum by ethrober, myflury.*

# cub3D

## Description

cub3D est un petit moteur de rendu 3D "à la Wolfenstein 3D", réalisé en C avec la MiniLibX. Le projet utilise la technique du **raycasting** : pour chaque colonne de l'écran, un rayon est lancé depuis le joueur et l'algorithme **DDA** (Digital Differential Analyzer) trouve le premier mur touché. La hauteur du mur affiché dépend de la distance parcourue par le rayon, et la texture appliquée dépend de la face touchée (nord, sud, est ou ouest).

Le programme prend en entrée un fichier de scène `.cub` qui décrit les textures, les couleurs du sol et du plafond ainsi que la carte.

### Fonctionnalités

- Parsing et validation du fichier `.cub` (textures, couleurs, carte)
- Vérification que la carte est entourée de murs (flood fill)
- Rendu en raycasting avec textures différentes selon l'orientation du mur
- Couleurs de sol et de plafond configurables
- Déplacements fluides (gestion des événements keydown et keyup)
- Rotation de la caméra
- Détection des collisions avec les murs
- Fermeture propre (touche `ESC` ou croix de la fenêtre)

## Instructions

### Prérequis

- Un compilateur `gcc` et `make`
- **Linux** : les bibliothèques X11 (`libx11-dev`, `libxext-dev`) et `libbsd-dev`
- **macOS** : OpenGL et AppKit (fournis avec le système)

### Compilation

```sh
make
```

Cela compile `libft`, `gnl` et la MiniLibX, puis génère l'exécutable `cub3D`. Les fichiers objets sont placés dans le dossier `objs/`, qui reproduit l'arborescence de `srcs/`.

| Commande | Effet |
| --- | --- |
| `make` | Compile le projet |
| `make clean` | Supprime les fichiers objets |
| `make fclean` | Supprime les fichiers objets et l'exécutable |
| `make re` | Recompile tout depuis zéro |

### Utilisation

```sh
./cub3D <chemin/vers/la/carte.cub>
```

### Contrôles

| Touche | Action |
| --- | --- |
| `W` | Avancer |
| `S` | Reculer |
| `A` | Se déplacer à gauche |
| `D` | Se déplacer à droite |
| `←` | Tourner la caméra à gauche |
| `→` | Tourner la caméra à droite |
| `ESC` | Quitter |

### Format du fichier `.cub`

Le fichier contient d'abord les informations sur les textures et les couleurs, puis la carte.

```
NO ./assets/north.xpm
SO ./assets/south.xpm
WE ./assets/west.xpm
EA ./assets/east.xpm

F 220,100,0
C 225,30,0

111111
100001
10N001
111111
```

- `NO`, `SO`, `WE`, `EA` : chemin vers la texture (format `.xpm`) de chaque orientation de mur
- `F` : couleur du sol, au format `R,G,B` (valeurs de 0 à 255)
- `C` : couleur du plafond, au format `R,G,B` (valeurs de 0 à 255)

Caractères autorisés dans la carte :

| Caractère | Signification |
| --- | --- |
| `1` | Mur |
| `0` | Espace vide |
| `N`, `S`, `E`, `W` | Position de départ du joueur et son orientation (un seul autorisé) |
| ` ` (espace) | Zone vide hors de la carte |

La carte doit être entièrement fermée par des murs. Si le fichier est invalide, le programme affiche `Error` suivi d'un message explicatif.

## Structure du projet

```
.
├── Makefile
├── cub3d.h
├── libft/          # Bibliothèque C personnelle
├── gnl/            # get_next_line
├── minilibx/       # MiniLibX (Linux et macOS)
├── srcs/
│   ├── main.c
│   ├── error.c
│   ├── parsing/    # Lecture et validation du fichier .cub
│   └── render/     # Raycasting, textures, déplacements, événements
└── objs/           # Fichiers objets (généré à la compilation)
```

## Resources

- [Lode's Computer Graphics Tutorial : Raycasting](https://lodev.org/cgtutor/raycasting.html) : le tutoriel de référence pour le raycasting et le DDA
- [Documentation de la MiniLibX](https://harm-smits.github.io/42docs/libs/minilibx) : guide de la MiniLibX par la communauté 42
- [Wolfenstein 3D](https://fr.wikipedia.org/wiki/Wolfenstein_3D) : le jeu qui a inspiré le projet

### Utilisation de l'IA

L'ia a été utilisée pour debug ainsi que créer ce README.md
