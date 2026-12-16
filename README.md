*This project has been created as part of the 42 curriculum by akivam, harici.*

# miniRT

## Description

miniRT is a small ray tracer written in C with the MiniLibX graphics library. It reads a scene description from a `.rt` file (a camera, lights and a few geometric objects) and renders the image by casting one ray per pixel, finding the nearest surface that the ray hits and computing its color with a simple lighting model.

The goal of the project is to understand the mathematics behind 3D rendering (vectors, ray/surface intersection, lighting, shadows) and to build it under the constraints of the 42 Norm: no `switch`, short functions, no global state, a hand-written parser and a clean separation between parsing, the rendering engine and the window code.

**Mandatory part**
- Objects: sphere, plane and cylinder (with caps).
- Lighting: ambient light, one point light with diffuse (Lambertian) shading, hard shadows.
- Camera with a horizontal field of view.
- A parser with explicit error messages (`Error` followed by the reason and the line number).
- ESC or the window's close button ends the program cleanly.

**Bonus part**
- Phong specular highlights.
- Checkerboard pattern (`checker:R,G,B`).
- Colored light and several lights per scene.
- Three more second-degree surfaces (cone, hyperboloid, paraboloid) solved by one generic quadric solver.
- Bump mapping, computed procedurally from the hit point (no image files are read).
- Beyond the subject: a multi-threaded block renderer with an automatic quality mode and an fps overlay, camera movement and mouse look, and selecting and moving objects and lights so that the shadows can be seen following them.

## Instructions

### Requirements
- Linux, `cc` (gcc or clang), `make`.
- The X11 development libraries that MiniLibX needs and zlib. On Debian or Ubuntu: `sudo apt install xorg libxext-dev libbsd-dev zlib1g-dev`.
- MiniLibX is not stored in the repository. If `mlx/` is missing, the Makefile tries to download `minilibx-linux.tgz` and build it. If the download is not possible (for example when `curl` and `wget` are blocked), put `minilibx-linux.tgz` in the root of the repository and run `make` again, it will be extracted and built.

### Build
```
make            # mandatory part
make bonus      # mandatory part plus the bonus features
make clean      # remove the object files
make fclean     # also remove the binary and the libraries
make re         # fclean, then make
make distclean  # fclean, and remove the downloaded MiniLibX
```
Both builds produce the same binary, `miniRT`. Switching from one to the other only relinks (the objects of each build live in `obj/` and `obj_bonus/`), and repeating the same target relinks nothing.

### Run
```
./miniRT scenes/valid/subject_example.rt
./miniRT scenes/bonus/quadric_test.rt     # needs the bonus build
```
The program takes exactly one argument, a file with the `.rt` extension. The window size is set at compile time in `engine/engine_settings.h` (`WIDTH`, `HEIGHT`).

### Scene file format
Fields are separated by spaces or tabs, empty lines are ignored. Vectors are written `x,y,z`, colors `R,G,B` (0 to 255). Directions have each component in `[-1, 1]` and are not the zero vector.

| Id | Parameters | Notes |
|---|---|---|
| `A` | `ratio R,G,B` | ambient light, ratio in `[0, 1]`, exactly once |
| `C` | `x,y,z direction fov` | camera, horizontal fov in `[0, 180]`, exactly once |
| `L` | `x,y,z brightness [R,G,B]` | brightness in `[0, 1]`; one light in the mandatory build, up to 200 colored lights in the bonus build |
| `sp` | `x,y,z diameter R,G,B` | sphere |
| `pl` | `x,y,z normal R,G,B` | plane |
| `cy` | `x,y,z axis diameter height R,G,B` | cylinder, `x,y,z` is its center |
| `co` | `x,y,z axis diameter height R,G,B` | cone (bonus), `x,y,z` is the apex, the base has the given diameter |
| `hy` | `x,y,z axis diameter slope height R,G,B` | hyperboloid (bonus), `diameter` is the narrowest width, `slope >= 0` |
| `pa` | `x,y,z axis diameter height R,G,B` | paraboloid (bonus), `x,y,z` is the vertex |

In the bonus build any object line may end with `checker:R,G,B` (checkerboard with that second color) and `bump:<value>` (bump strength in `[0, 1]`), in any order.

```
A 0.2 255,255,255
C 0,0,-7 0,0,1 70
L 5,5,-5 0.7
L -6,4,-2 0.35 255,160,160
pl 0,-2,0 0,1,0 0,180,0 checker:255,255,255
sp 0,0,0 2 255,0,0 bump:0.3
```
Example scenes are in `scenes/valid/` (they are accepted), `scenes/invalid/` (each one is rejected for one reason, the program exits with status 1) and `scenes/bonus/`.

### Controls (bonus build)
| Key | Action |
|---|---|
| `W A S D` or the arrow keys | walk |
| `M` | mouse look on / off |
| `TAB` | select the next object or light |
| `J L I K U O` | move the selected one (left, right, away, toward, up, down, relative to the camera) |
| `Q` | quality mode: auto, low, full |
| `T` | number of render threads |
| `F` / `H` | hide the overlay / the key help |
| `ESC` | quit |

In `auto` mode the image is drawn coarsely only while something moves and in full quality when it stops.

### Project layout
```
main.c, main_bonus.c   entry points
lexer/, parser/        .rt file reading, validation and error reporting
engine/                camera, rays, intersections, lighting, shadows (and the bonus features)
render/                window, pixel writing, block and thread rendering, overlay
events/                key and mouse handling, the interactive loop
math/                  small vector library (libmath3d.a)
lib/                   libft and a garbage collector used by the parser
scenes/                example scenes
```
Bonus code lives in `*_bonus.c` and `*_bonus.h` files. The bonus build replaces a few mandatory files (`intersect.c`, `lighting.c`, `shadow.c`, `dispatch.c`, `parse_objects.c`) by their `_bonus` versions, and the mandatory files never include a bonus header.

### Technical choices
- **No `switch`:** objects are dispatched through an array of function pointers indexed by the object type. A thin wrapper per shape gives every intersection function the same signature.
- **One solver for three surfaces:** a cone, a hyperboloid and a paraboloid are all surfaces of revolution, `|q_perp|² = A·s² + B·s + C`, so a single function solves the intersection and each shape only provides its `A`, `B`, `C` and height range.
- **Horizontal fov:** the angle of the scene file sets the width of the viewport, its height follows from the aspect ratio.
- **Cheaper shadow rays (bonus):** a shadow ray is skipped when the surface faces away from the light, and it stops at the first blocker instead of looking for the nearest one.
- **Threads (bonus):** thread `i` draws rows `i, i+n, i+2n...` of blocks, so every thread gets a similar share of the work and no lock is needed because the scene is only read.
- The formulas and their derivations are written down in [formulas.md](https://github.com/suatkvam/miniRT/blob/master/formulas.md), kept in akivam's personal copy of the project because this repository holds no other Markdown file.

### Known limitations
- A scene holds at most 300 objects and 200 lights (fixed-size arrays); a scene with more is rejected with an error message.
- A sphere or a cylinder is not visible when the camera is inside it (only the nearest root of the intersection equation is tried).
- The checkerboard and bump patterns depend on the world position of the hit point, so they do not move with an object that is being moved.

## Resources

**References**
- Peter Shirley, *Ray Tracing in One Weekend* series: https://raytracing.github.io/
- Scratchapixel, *Introduction to Ray Tracing*: https://www.scratchapixel.com/
- Pharr, Jakob, Humphreys, *Physically Based Rendering*: https://pbr-book.org/
- Jamis Buck, *The Ray Tracer Challenge* (book)
- Phong reflection model: https://en.wikipedia.org/wiki/Phong_reflection_model
- Line-sphere intersection: https://en.wikipedia.org/wiki/Line%E2%80%93sphere_intersection
- Quadric surfaces: https://en.wikipedia.org/wiki/Quadric
- Rodrigues' rotation formula: https://en.wikipedia.org/wiki/Rodrigues%27_rotation_formula
- Bump mapping: https://en.wikipedia.org/wiki/Bump_mapping
- MiniLibX documentation (42 Docs): https://harm-smits.github.io/42docs/libs/minilibx
- POSIX threads: `man pthread_create`, `man pthread_join`

**Use of AI**

An AI assistant (Claude, by Anthropic) was used during the project. It was used for the following tasks:
- **Explaining the mathematics.** The derivations behind the camera model, the ray-sphere, ray-plane and ray-cylinder intersections, the lighting model and shadows were explained step by step; the mandatory engine (camera, rays, intersections, lighting, shadows, render loop) was written by hand and the assistant reviewed it and pointed out bugs, for example a float comparison that never fired and a division by zero for a ray parallel to a cylinder's axis.
- **Debugging and tooling.** Reading compiler and linker errors, Makefile problems (relinking, stale objects, the MiniLibX download), Norm violations and valgrind output.
- **Bonus code.** First drafts of the generic quadric solver, the bonus parser lines for `co`, `hy` and `pa`, the procedural bump map, the threaded block renderer, the interactive loop with the fps overlay and quality modes, the mouse look, and the selection and movement of objects and lights. akivam adapted, compiled and tested these drafts and fixed them where they were wrong.
- **Documentation and scenes.** [formulas.md](https://github.com/suatkvam/miniRT/blob/master/formulas.md) (the formulas and the architecture notes), this README and several test scenes were written with its help. A separate showcase website that explains the project was also built with AI assistance; it is not part of this repository.

**The lexer and the parser (harici).**
For this part, AI was used to learn and understand concepts and to choose
clear English names for variables, functions and files, so that the
terminology and the code stay readable. AI was also used to write the git
commit messages in English. harici wrote the lexer and the parser without
AI-generated code.