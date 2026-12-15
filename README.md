# cub3D

<p align="center">
  <img src="docs/images/project-overview.png" width="100%" alt="Cub3D presentation: a top-down view of the repository's map beside a textured first-person illustration generated from its map and wall textures." />
</p>

<p align="center">
  <strong>A 2D map. A little trigonometry. A world to explore.</strong><br />
  C · MiniLibX · X11 · Raycasting · 1337 / 42 Network
</p>

Built together by **[Mr. Amin (@MrAmine999)](https://github.com/MrAmine999)** and **[Hamza Dazia (@HamzaDazIA)](https://github.com/HamzaDazIA)**.

cub3D is our first-person raycasting project: a grid of walls and empty spaces becomes a textured scene that you can walk through. It brings together map parsing, geometry, pixel buffers, keyboard input, and manual memory management in C.

[Features](#features) · [Build and run](#build-and-run) · [Controls](#controls) · [How it works](#how-it-works) · [Map format](#map-format)

> The overview above is a documentation illustration generated from this repository's `map.cub` and wall textures. It is not a captured gameplay screenshot.

## Features

| Core renderer | Bonus mode |
| --- | --- |
| First-person view with a 60° field of view | A top-down minimap |
| Directional north/south/east/west wall textures | Doors that open and close |
| Configurable floor and ceiling colors | Mouse-controlled rotation |
| Movement, strafing, rotation, and wall collisions | Animated weapon overlay |
| `.cub` parsing and map validation | Door placement checks and door collisions |

The renderer uses a **1920 × 1080** window by default. These values, the field of view, movement speed, and rotation step are defined in [`mendatory/cub3d.h`](mendatory/cub3d.h) and [`bonus/cub3d_bonus.h`](bonus/cub3d_bonus.h).

## Build and run

This version targets **Linux with an X11 display**. On Windows, use a Linux environment with graphical application support, such as WSL with WSLg.

### 1. Install dependencies

On Ubuntu or Debian:

```bash
sudo apt-get update
sudo apt-get install build-essential git libx11-dev libxext-dev libbsd-dev
```

### 2. Get the project and MiniLibX

```bash
git clone https://github.com/MrAmine999/cub3d.git
cd cub3d
git clone https://github.com/42paris/minilibx-linux.git minilibx-linux
```

Libft is included in the repository. MiniLibX must be added as `minilibx-linux/`, matching the paths expected by the Makefile and headers.

### 3. Build and launch

The current sources call `mlx_get_mlx_addr`; upstream MiniLibX names that function `mlx_get_data_addr`. The compatibility define below maps the call to the upstream function without editing the source:

```bash
# Core version
make CFLAGS="-Wall -Wextra -Werror -Dmlx_get_mlx_addr=mlx_get_data_addr"
./cub3D map.cub

# Bonus version
make bonus CFLAGS="-Wall -Wextra -Werror -Dmlx_get_mlx_addr=mlx_get_data_addr"
./cub3D_bonus map_bonus.cub
```

Run from the repository root so relative texture paths resolve correctly. A working graphical display is required; a terminal-only SSH session will not open the game window.

| Command | Effect |
| --- | --- |
| `make clean` | Remove object files and clean the libraries |
| `make fclean` | Also remove both game executables |
| `make re` | Clean and rebuild the core version |
| `make bre` | Clean and rebuild the bonus version |

When rebuilding with upstream MiniLibX, pass the same `CFLAGS="..."` compatibility setting to `make re` or `make bre`.

## Controls

| Input | Action |
| --- | --- |
| `W` / `S` | Move forward / backward |
| `A` / `D` | Strafe left / right |
| `←` / `→` | Rotate left / right |
| `Esc` or the window close button | Exit |
| Mouse movement | Rotate the view in bonus mode |
| `Space` | Toggle doors in adjacent tiles in bonus mode |

The weapon overlay cycles through animation frames automatically; the current code does not bind a shooting action to a key.

## How it works

<p align="center">
  <img src="https://upload.wikimedia.org/wikipedia/commons/1/15/Raycasting.svg" width="460" alt="Educational diagram showing rays travelling from a player through a two-dimensional grid until they meet walls." />
</p>

<p align="center"><sub>Raycasting diagram by Björn Ebbinghaus, via <a href="https://commons.wikimedia.org/wiki/File:Raycasting.svg">Wikimedia Commons</a>, dedicated to the public domain under <a href="https://creativecommons.org/publicdomain/zero/1.0/">CC0 1.0</a>. An illustration of the technique, not a screenshot of this project.</sub></p>

1. **Read the world.** The parser loads texture paths, RGB colors, the map, and one player start position. It validates the configuration and checks that walkable tiles are enclosed.
2. **Cast a ray for each screen column.** Rays span the player's field of view. This implementation checks horizontal and vertical grid intersections separately, then selects the closer hit.
3. **Correct the distance.** Multiplying the hit distance by the cosine of the ray's angle relative to the view direction prevents the fish-eye effect.
4. **Project the wall.** A nearby wall occupies a taller vertical slice; a distant wall occupies a shorter one.
5. **Sample the texture.** The hit's orientation selects a wall texture. The impact position selects its column; texture pixels are scaled onto the wall slice.
6. **Present the frame.** The renderer fills the ceiling and floor, draws the walls, adds bonus overlays when enabled, and sends the pixel buffer to the window.

The core projection is:

```text
projection_plane = (screen_width / 2) / tan(field_of_view / 2)
corrected_distance = hit_distance × cos(ray_angle - player_angle)
wall_height = (tile_size / corrected_distance) × projection_plane
```

Start with [`render_walls.c`](mendatory/render_walls.c), [`raycasting.c`](mendatory/raycasting.c), [`ray_horizontal_hit.c`](mendatory/ray_horizontal_hit.c), and [`ray_vertical_hit.c`](mendatory/ray_vertical_hit.c).

## Map format

A `.cub` file contains four texture paths, two RGB colors, and the map as its final section:

```text
NO ./textures/wall1.xpm
SO ./textures/wall2.xpm
WE ./textures/wall3.xpm
EA ./textures/wall4.xpm

F 48,48,48
C 114,114,114

1111111
1000001
10E0001
1000001
1111111
```

| Value | Meaning |
| --- | --- |
| `NO`, `SO`, `WE`, `EA` | Paths to the four directional XPM wall textures |
| `F`, `C` | Floor and ceiling RGB colors; each component is 0–255 |
| `1` | Wall |
| `0` | Walkable space |
| `N`, `S`, `E`, `W` | The single player start and initial facing direction |
| Space | Void outside the walkable map |
| `D` | Closed door in a bonus map |

Use exactly one player start. Keep the map enclosed, preserve meaningful spaces, and place the map after the configuration. In bonus mode, the parser validates door placement; opening a door changes its tile to `d` at runtime.

The included [`map.cub`](map.cub) and [`map_bonus.cub`](map_bonus.cub) are ready-made examples.

## Project structure

```text
.
├── main.c                 # Core initialization and rendering loop
├── main_bonus.c           # Bonus initialization, mouse input and overlays
├── mendatory/             # Core renderer and movement (original folder name)
│   ├── parsing/           # Map, texture, color and player validation
│   └── get_next_line/     # Line-by-line input
├── bonus/                 # Doors, minimap, weapon animation and bonus renderer
├── libft/                 # Included C utility library
├── textures/              # Wall, door and weapon XPM assets
├── docs/                  # README visuals and their generator
├── map.cub
├── map_bonus.cub
└── Makefile
```

## Resources and visuals

- [MiniLibX for Linux](https://github.com/42paris/minilibx-linux) — the graphics library used by this project.
- [Lode's raycasting tutorial](https://lodev.org/cgtutor/raycasting.html) — a useful explanation of the general technique; its vector/DDA implementation differs from this project's angle-based horizontal/vertical intersection approach.
- [Wikimedia raycasting diagram](https://commons.wikimedia.org/wiki/File:Raycasting.svg) — Björn Ebbinghaus, CC0 1.0.
- [Visual generator](docs/generate_visuals.py) — recreates the overview from the repository's map and textures using Python 3 and Pillow. Run `python docs/generate_visuals.py` from the repository root.
