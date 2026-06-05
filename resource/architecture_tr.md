# miniRT Architecture

## Team

| Role   | Branch           |
|--------|------------------|
| akivam | feature/engine   |
| harici | feature/parser   |

## Flow

    Read File -> Tokenize -> Parse -> Scene (const) -> Engine -> Render
    [harici  ----------------------------------]   [akivam --------]
                                                          ^
                                                       math lib

## Responsibility

**harici** - feature/parser
- .rt dosyasını okur, tokenize eder
- Dispatch tablosu ile parse eder
- const t_scene doldurur, akivam'a verir

**akivam** - feature/engine
- const t_scene alır
- Her pixel için ray cast hesaplar
- MLX buffer'a yazar, ekrana basar

## Interface

    // harici
    const t_scene *scene = parse(argv[1]);

    // akivam
    render(scene, mlx);

## Shared

- includes/types.h — akivam yazar, harici kullanır
- lib/ — libft, gc, mlx
- Makefile
- main.c

## Bonus

make bonus mandatory üzerine yazar, aynı binary.

- Specular reflection (Phong)
- Checkerboard
- Colored + multi-spot lights
- Cone
- Bump map
- Multithreading (pthread)