# miniRT Architecture

## Team

| Role | Branch |
|------|--------|
| akivam | feature/engine |
| harici | feature/parser |

## Flow

```
Read File -> Tokenize -> Parse -> Scene (const) -> Engine -> Render
[harici  ----------------------------------------]   [akivam --------]
                                                              ^
                                                           math lib
```

## Responsibility

**harici** — feature/parser
- Reads and tokenizes the .rt file
- Parses using dispatch table
- Builds const t_scene and passes it to akivam

**akivam** — feature/engine
- Receives const t_scene
- Casts rays for each pixel
- Writes result to MLX buffer and displays

## Interface

```c
// harici produces
const t_scene *scene = parse(argv[1]);

// akivam consumes
render(scene, mlx);
```

## Shared

- `includes/types.h` — written by akivam, used by both
- `lib/` — libft, gc, mlx
- `Makefile`
- `main.c`

## Bonus

`make bonus` overwrites mandatory, produces same binary.

- Specular reflection (Phong)
- Checkerboard pattern
- Colored and multi-spot lights
- Cone object
- Bump map textures
- Multithreading (pthread)
