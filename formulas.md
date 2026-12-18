# miniRT Engine - Formulas & Architecture

## 1. Ray Equation

```
P(t) = origin + t * direction
```

- `origin`: starting point of the ray (`t_3D_vec`)
- `direction`: normalized direction vector (`t_3D_vec`)
- `t`: scalar distance along the ray (not stored in `t_ray`, computed during intersection tests)

**Implementation:** `init_ray()`, `ray_at()` in `ray.c`

---

## 2. Camera Local Basis Vectors (forward, right, up)

```
forward = normalize(dir)
right   = normalize(cross(world_up, forward))
up      = cross(forward, right)
```

- `world_up` is normally `(0, 1, 0)`.
- Edge case: if `forward` is (near-)parallel to `world_up` (`|dir.y| > 0.999`), swap `world_up` to `(1, 0, 0)` to avoid a zero-length cross product. The test has to be a comparison with a threshold: `== 0.999f` on a float almost never fires, and a camera looking straight up or down (`dir = (0, 1, 0)`, which the parser accepts) would then get a zero `right` vector and a broken image.

**Implementation:** `get_camera_vec()` in `camera.c`

---

## 3. Viewport Height & Width (from FOV)

```
viewport_width  = 2 * tan(fov_in_radians / 2)
viewport_height = viewport_width * (HEIGHT / WIDTH)
```

- The FOV of the `.rt` file (and of the subject) is the **horizontal** field of view, so it sets the width of the viewport; the height follows from the aspect ratio of the window. An earlier version applied the angle to the height (a vertical FOV), which showed a wider picture than the file asked for on a window wider than tall; scenes written for that version now show a narrower view and may need the camera pulled back.
- `fov` is clamped to [1, 179] degrees before use: `tan(90°)` is infinite and `tan(0°)` collapses the image.
- Check: with `fov = 90` the half width of the viewport is exactly 1, so at distance 5 in front of the camera the picture covers `x ∈ [-5, 5]`, whatever the window height.

**Implementation:** `get_viewport_height()`, `get_viewport_width()`, `get_viewport()` in `camera.c` / `generate_ray.c`

---

## 4. NDC (Normalized Device Coordinates)

```
ndc_x = (2 * (x + 0.5) / WIDTH)  - 1
ndc_y = 1 - (2 * (y + 0.5) / HEIGHT)
```

**Implementation:** `get_ndc()` in `generate_ray.c`

---

## 5. Ray Generation (pixel → ray)

```
viewport_point = camera.pos + forward
                 + right * (ndc.x * viewport_width  / 2)
                 + up    * (ndc.y * viewport_height / 2)

ray.origin    = camera.pos
ray.direction = normalize(viewport_point - camera.pos)
```

**Implementation:** `generate_ray()` in `generate_ray.c`

---

## 6. Ray-Sphere Intersection

```
oc = ray.origin - sphere.center
a = dot(ray.dir, ray.dir)
b = 2 * dot(ray.dir, oc)
c = dot(oc, oc) - radius²
discriminant = b² - 4ac
```

- `discriminant < 0` → no intersection
- nearest valid root: `t = (-b - sqrt(discriminant)) / (2a)`, reject `t < 0`

Normal: `normalize(hit_point - sphere.center)`

**Implementation:** `intersect_sphere.c`

---

## 7. Ray-Plane Intersection

```
denom = dot(ray.dir, normal)
if |denom| < EPSILON: parallel, no intersection

t = dot(plane.point - ray.origin, normal) / denom
```

Reject `t < 0`. The normal is `plane.normal`, turned to face the ray: when `denom > 0` (the ray travels along the normal, so the plane is seen from its back) the normal is negated. This way both sides of a plane are lit correctly; without it, a light on the camera's side gave no diffuse light to a plane seen from behind and the plane stayed at its ambient color.

**Implementation:** `intersect_plane.c`

---

## 8. Ray-Cylinder Intersection

### 8.1 Perpendicular decomposition
```
proj_len = dot(v, axis)
v_perp   = v - proj_len * axis
```
**Implementation:** `get_perpendicular()` in `intersect_cylinder_utils.c` (also reused by the bonus quadric solver, §16)

### 8.2 Lateral (infinite) surface
Same quadratic shape as sphere, using `oc_perp`/`dir_perp` instead of raw `oc`/`dir`.
**Implementation:** `calc_discriminant()`, `solve_t()` in `intersect_cylinder_utils.c`

### 8.3 Height bound check
```
height_along_axis = dot(hit_point - center, axis)
valid if -height/2 <= height_along_axis <= height/2
```
**Implementation:** `is_within_height()` in `intersect_cylinder_utils.c`

### 8.4 Caps (top / bottom disks)
Plane intersection restricted to a disk of `radius`, tested for both `sign = +1` (top) and `sign = -1` (bottom); nearer valid cap wins.
**Implementation:** `intersect_cap()`, `intersect_caps()` in `cylinder_caps.c`

### 8.5 Lateral surface normal
```
normal = normalize(get_perpendicular(hit_point - center, axis))
```
**Implementation:** `get_cylinder_normal()` in `cylinder_normal.c`

### 8.6 Combining side + caps
`intersect_cylinder()` picks whichever of (lateral surface, nearest cap) has the smaller valid `t`.
**Implementation:** `intersect_cylinder()` in `intersect_cylinder.c`

---

## 9. Scene Dispatcher (enum + function pointer array)

42 Norm forbids `switch`/`case`. Each shape-specific intersect function is wrapped to a common signature:
```
typedef t_bool (*t_intersect_func)(t_ray, t_object, t_hit *);
```
A static array indexed directly by `t_obj_type` selects the right wrapper — no conditionals. `intersect_scene()` loops over every object (`while`, no `for`) and keeps the nearest valid hit.

- Mandatory: `OBJ_SPHERE=0, OBJ_CYLINDER=1, OBJ_PLANE=2` → `obj_wrap[3]`
- Bonus: adds `OBJ_CONE=3, OBJ_HYPERBOLOID=4, OBJ_PARABOLOID=5` → `obj_wrap[OBJ_COUNT]`

**Array order must equal enum order.** A missing entry is `NULL` → calling it segfaults.

The array size is the number of object **types**, not the number of objects in the scene. A scene with 50 spheres and 3 cones still uses a 6-entry array; `intersect_scene()` loops 53 times.

**Implementation:** `wrap_sphere/plane/cylinder()`, `get_intersect_func()`, `intersect_scene()` in `intersect.c` (bonus: `intersect_bonus.c`)

**Bonus version of `intersect_scene()`:** instead of a `found` flag it remembers the **index** of the nearest object. The surface effects (checker color, bump normal, §15 and §18) are applied **once**, after the loop, to the winning hit only (`apply_texture()`), not to every candidate that a nearer object later replaces. `get_intersect_func()` is public in the bonus build because `shadow_bonus.c` (§19) uses it too.

---

## 10. Lighting

### 10.1 Ambient
```
ambient.r = hit.color.r * ambient.ratio * (ambient.color.r / 255)
   (same for g, b)
```
Applied once per scene, independent of any light — the "never fully black" base color.
**Implementation:** `calc_ambient()` in `ambient_lighting.c`

### 10.2 Diffuse (Lambertian reflection)
```
light_dir = normalize(light.pos - hit.point)
diffuse_factor = max(0, dot(hit.normal, light_dir))

result.r = hit.color.r * (light.color.r / 255) * light.brightness * diffuse_factor
   (same for g, b)
```
`dot(normal, light_dir)` measures how directly the surface faces the light: 1 = facing it head-on, 0 = perpendicular or facing away. `max(0, ...)` (via `maxf`) prevents negative contributions from lights behind the surface.
**Implementation:** `calc_diffuse()` in `diffuse_lighting.c`, `maxf()` in math lib

### 10.3 Combining + clamping
```
result = ambient
for each light in scene:
    if not in shadow: result += diffuse(light)
result = clamp(result, 0, 255)
```
**Implementation:** `calc_lighting()`, `clamp_color()` in `lighting.c`

---

## 11. Shadows

A second ray ("shadow ray") is cast from the hit point toward each light. If it hits another object *before* reaching the light, that light's diffuse contribution is skipped for this point.

```
shadow_origin = hit.point + hit.normal * EPSILON   // avoid self-intersection ("shadow acne")
light_dir     = normalize(light.pos - shadow_origin)
light_dist    = length(light.pos - shadow_origin)

shadow_ray = init_ray(shadow_origin, light_dir)
in_shadow = intersect_scene(shadow_ray, scene, &shadow_hit)
            AND shadow_hit.t < light_dist
```

**Why offset by `normal * EPSILON`:** floating-point imprecision can place the computed hit point slightly *inside* the surface it came from, causing the shadow ray to immediately re-intersect its own origin object. Nudging the origin outward along the normal avoids this false positive.

**Implementation:** `is_in_shadow()` in `shadow.c`, integrated into `calc_lighting()`'s per-light loop. The bonus build replaces `shadow.c` with `shadow_bonus.c` (any-hit, §19.2).

---

## 12. Dispatch / Adapter Pattern (general note)

Function-pointer dispatch requires every dispatched function to share an identical signature. When the underlying functions differ (e.g. `intersect_sphere(t_ray, t_sphere, t_hit*)` vs `intersect_plane(t_ray, t_plane, t_hit*)`), a thin **wrapper/adapter** function is written per case to present a uniform interface — this is the same pattern known elsewhere as the *Adapter Pattern* (OOP), dispatch tables (OS kernels, e.g. Linux `file_operations`), callbacks (GUI event handlers), and comparator functions (`qsort`).

The bonus quadrics use the adapter pattern **twice** (see §16.7): shape → `t_quadric`, then `t_object` → common dispatcher signature.

---

# BONUS FORMULAS (all code lives in `*_bonus.c/h`)

## 13. Specular (Phong highlight)

```
reflect_dir = 2 * dot(n, l) * n - l          (l = normalize(light.pos - hit.point))
view_dir    = normalize(cam_pos - hit.point)
spec        = powf(maxf(0, dot(view_dir, reflect_dir)), SHININESS)

result.rgb  = light.color * light.brightness * SPECULAR_STRENGTH * spec
```

- `reflect_dir` is `l` mirrored around the surface normal (like a billiard ball bouncing off a wall). Computed inline with `vec3_mul`, no separate `vec3_reflect`.
- Highlight takes the **light's** color (not the object's), so it looks like a white glint.
- Skipped (returns black) when `dot(n, l) <= 0` — surface faces away from the light.
- Added per unblocked light, before the final clamp.

**Implementation:** `calc_specular()` in `specular_lighting_bonus.c`, called from `calc_lighting()` in `lighting_bonus.c`

---

## 14. Colored / Multiple Lights

Diffuse already multiplies by `light.color / 255`, so colored lights work with no extra math. Several lights = loop over `scene->light[]`; each light has its own shadow test and its contribution is summed, then the total is clamped to [0, 255].

---

## 15. Checkerboard

```
q = floor((p.x + 0.001) / S) + floor(p.y / S) + floor(p.z / S)     (S = CHECKER_SIZE)
if (q & 1) == 0 → object color, else → checker_color
```

- `& 1` instead of `% 2`: in C, `%` keeps the sign of negative numbers (`-3 % 2 == -1`), so `== 1` comparisons fail for negative coordinates. `& 1` works on two's complement.
- `+ 0.001` on x avoids flicker when a plane sits exactly on a cell boundary.
- Only objects with `checker = 1` are tiled. The object array must be zeroed (`ft_bzero`) so unset objects get `checker = 0` — otherwise garbage memory turns everything into a checkerboard.

- In a `.rt` file the pattern is switched on per object with a trailing token `checker:R,G,B` (the second color), handled in `dispatch_bonus.c`.

**Implementation:** `checker_color()` in `checker_bonus.c`, applied to `hit.color` by `apply_texture()` (`texture_bonus.c`) on the nearest hit (§9, §18)

---

## 16. Second-Degree Surfaces: Cone / Hyperboloid / Paraboloid

### 16.1 Why one generic solver instead of three

The subject asks for (at least) one second-degree object. All three are **surfaces of revolution**: take a 2D curve `r(s)` ("radius at height `s`") and spin it 360° around an axis.

| Shape | Curve being spun | r(s)² |
|---|---|---|
| Cylinder (mandatory) | line parallel to axis | `r²` (constant) |
| Cone | line at an angle to axis | `k²·s²` |
| Hyperboloid (1 sheet) | hyperbola | `r0² + slope²·s²` |
| Paraboloid | parabola | `k·s` |

Every `r(s)²` above fits one polynomial `A·s² + B·s + C`. So one solver handles all three; each shape only supplies its `A, B, C` and height range. Adding a shape = one small converter function, no new math. Special cases fall out for free: a hyperboloid with `slope = 0` is a cylinder, one with `r0 = 0` is a cone.

### 16.2 The surface equation

Axis through `origin` with unit direction `v`. For any point `P`:
```
w      = P - origin
s      = dot(w, v)          height of P along the axis
q_perp = w - s·v            P's sideways offset from the axis (vector)
```
`P` is on the surface when its distance from the axis equals the radius at that height:
```
|q_perp|² = A·s² + B·s + C
```

### 16.3 Substituting the ray → a, b, c

Ray: `P(t) = O + t·D`. Split both `D` and the start offset into "along axis" and "perpendicular" parts:
```
w0     = O - origin
dv     = dot(D, v)          how fast height changes per unit t
wv     = dot(w0, v)         height at t = 0
D_perp = D - dv·v
w_perp = w0 - wv·v

s(t)      = wv + t·dv
q_perp(t) = w_perp + t·D_perp
```
Plug into the surface equation, move everything to the left, group by power of `t`:
```
a = |D_perp|²              - A·dv²
b = 2·dot(D_perp, w_perp)  - 2·A·dv·wv - B·dv
c = |w_perp|²              - A·wv²     - B·wv   - C
```
Left column comes from `|q_perp(t)|²`, right column from `A·s(t)² + B·s(t) + C`.
With `A = B = 0, C = r²` this is exactly the cylinder's equation (§8.2).

**Implementation:** `calc_coefficients()` (static) — `w` is reused (first `w0`, then `w_perp`) to stay within Norm's 5-variable limit. Returns `t_quadratic_coefs {a, b, c}` (separate from mandatory `t_quadratic`, which has no `c` field).

### 16.4 Solving for t

- **`|a| < EPSILON` → linear case.** The quadratic formula divides by `2a`, so it can't be used. The equation drops to `b·t + c = 0` → `t = -c / b` (if `|b| < EPSILON` too: no hit). Happens when the ray is parallel to a cone's side line, or — commonly — parallel to a paraboloid's axis (`A = 0`, `D_perp = 0`), e.g. camera looking straight into it. Unlike the cylinder (where an axis-parallel ray simply misses the side), here the ray *can* still hit, so returning FALSE would be wrong.
  **Implementation:** `solve_linear()` (static)
- Otherwise `disc = b² - 4ac`, `disc < 0` → miss.
- Compute both roots `t0, t1`, **swap so `t0 <= t1`** (`a` can be negative for cone/hyperboloid, which flips the order).
- **Try both roots**, smaller first. The first one passing the range check wins. The near root alone is not enough: the infinite cone equation describes *two* mirrored cones joined at the apex, so the near root may land on the mirror half (or outside the height), while the far root is the real visible surface.
  **Implementation:** `solve_quadric()`

### 16.5 Range check (s_min / s_max)

The equation alone describes an **infinitely long** surface. `s_min` / `s_max` cut it to the finite shape: the heights along the axis where the shape starts and ends. A root is valid only if:
```
t > EPSILON                                   (in front of the ray)
s_min <= dot(ray_at(t) - origin, v) <= s_max  (on the kept part of the surface)
```
Same idea as the cylinder's `is_within_height()` (§8.3), but each shape supplies its own range.

**Implementation:** `in_range()` (static)

### 16.6 Normal

Gradient of `F = |q_perp|² - A·s² - B·s - C` (halved, then normalized):
```
normal = normalize(q_perp - (A·s + B/2)·v)
if dot(normal, D) > 0: normal = -normal
```
- `q_perp` points straight away from the axis ("outward"); the second term tilts it along the axis because the radius changes with height. With `A = B = 0` it reduces to the cylinder normal (§8.5).
- Flip: if the normal points the same way as the ray, we are looking at the inside of the surface (e.g. into an open cone). Flipping keeps lighting correct.

**Implementation:** `quadric_normal()`

### 16.7 Shape parameters (converters)

Each converter fills a `t_quadric` (`origin, axis, qa, qb, qc, s_min, s_max, color`). The axis is normalized here because `s = dot(w, v)` assumes a unit axis.

| Shape | origin | qa (A) | qb (B) | qc (C) | s_min | s_max |
|---|---|---|---|---|---|---|
| Cone | apex | `k²`, `k = (d/2)/h` | 0 | 0 | 0 | h |
| Hyperboloid | center | `slope²` | 0 | `r0²`, `r0 = d/2` | `-h/2` | `h/2` |
| Paraboloid | vertex | 0 | `(d/2)²/h` | 0 | 0 | h |

- **Cone:** apex at `s = 0`, radius grows linearly to `d/2` at `s = h`.
- **Hyperboloid:** `d` = throat (narrowest) diameter at `s = 0`; `slope` = how fast it widens (far from the center it behaves like a cone with that slope). Symmetric, so `s_min = -s_max`. Example: `d = 2, slope = 1, h = 4` → throat r = 1, ends (s = ±2) r = √5 ≈ 2.24.
- **Paraboloid:** vertex at `s = 0`, radius reaches `d/2` at `s = h`.
- `k * k` is used instead of `powf(k, 2)`: a single multiply vs a general function call (matters per pixel × per object; the mandatory build has no `-O` flag).
- `h <= 0` divides by zero → the parser must reject it.
- Shapes are **open** (no caps).

**Implementation:** `cone_to_quadric()`, `hyperboloid_to_quadric()`, `paraboloid_to_quadric()` in `quadric_shapes_bonus.c`

### 16.8 Wiring (two-layer adapter)

```
obj_wrap[OBJ_CONE] → wrap_cone(ray, obj, hit)
                       → cone_to_quadric(obj.shape.cone)     shape → t_quadric
                       → intersect_quadric(ray, quadric, hit)
                            ├─ solve_quadric()      → t
                            ├─ ray_at()             → hit->point
                            ├─ quadric_normal()     → hit->normal
                            └─ quadric.color        → hit->color
```
Color travels inside `t_quadric`, so the wrappers are one-liners, same pattern as mandatory `wrap_sphere()`.

**Implementation:** `intersect_quadric()`, `wrap_cone()`, `wrap_hyperboloid()`, `wrap_paraboloid()` in `wrap_quadrics_bonus.c`; prototypes in `engine_bonus.h`

### 16.9 File layout (Norm: ≤ 5 functions per file)

| File | Functions |
|---|---|
| `quadrics_bonus.c` | `calc_coefficients`*, `in_range`*, `solve_linear`*, `solve_quadric`, `quadric_normal` |
| `quadric_shapes_bonus.c` | `cone_to_quadric`, `hyperboloid_to_quadric`, `paraboloid_to_quadric` |
| `wrap_quadrics_bonus.c` | `intersect_quadric`, `wrap_cone`, `wrap_hyperboloid`, `wrap_paraboloid` |

`*` = static, not in the header.

`t_quadric` and `t_quadratic_coefs` live in `engine_bonus.h` (engine-internal, parser never sees them). Scene structs `t_cone`, `t_hyperboloid`, `t_paraboloid` and their `t_shape` union fields live in `types_bonus.h` (filled by the parser).

### 16.10 Sanity test (cone)

Apex (0,0,0), axis (0,1,0), d = 2, h = 2 (`k = 0.5`, `A = 0.25`). Ray from (0,1,-5), dir (0,0,1):
```
w0 = (0,1,-5)   dv = 0   wv = 1   D_perp = (0,0,1)   w_perp = (0,0,-5)
a = 1   b = -10   c = 25 - 0.25 = 24.75
disc = 100 - 99 = 1   →   t0 = (10 - 1) / 2 = 4.5
hit = (0,1,-0.5), s = 1 ∈ [0, 2]  ✓
```
At height 1 the cone's radius is `0.5`, so the ray must hit at `z = -0.5` → `t = 4.5`.

**Planned .rt formats:** `co apex axis d h RGB`, `hy center axis d slope h RGB`, `pa vertex axis d h RGB`

---

## 17. Bonus Build Isolation

- `types_bonus.h` (guard `TYPES_BONUS_H` + `# define TYPES_H`) is forced into every bonus object with `-include`; it replaces `types.h`.
- Bonus objects go to `obj_bonus/`; mandatory `intersect.c` / `lighting.c` / `shadow.c` / `dispatch.c` / `parse_objects.c` are filtered out and replaced by their `_bonus` versions.
- Mandatory files never include `*_bonus.h`. Bonus-only features (`pthread`, `usleep`, `sysconf`, the font and mouse code) live only in `*_bonus.c` files.
- `make` and `make bonus` produce the same binary name. Each build links through a **stamp file** (`obj/.linked`, `obj_bonus/.linked`) and deletes the other build's stamp. So switching from one to the other relinks (the objects are already up to date, only the link step runs), while running the same target twice relinks nothing ("Nothing to be done").
- Header changes: the build uses `-MMD -MP` and `-include`s the generated `.d` files, so an object is rebuilt when a header it includes changes (a changed struct layout like `t_object` otherwise left stale objects that crashed at run time).
- `-pthread` is only in the bonus flags, as is any optimization flag. `math/Makefile` stays without `-O2`, so the mandatory library is built the plain way.
- Generic math helpers (e.g. `vec3_mul`) stay in `libmath3d` without a `_bonus` suffix — `_bonus` is for features, not shared utilities.

### MiniLibX in the Makefile
- Presence is checked via `mlx/Makefile`, not the `mlx/` directory (an empty dir must not skip the download or break `clean`).
- Download uses `curl -f` (HTTP errors count as failure), the archive is verified with `gzip -t`, a manually placed `minilibx-linux.tgz` is used if present. On any failure: partial files removed, clear message, `exit 1`.
- MLX is built with `CC="$(CC) -std=gnu17"`: minilibx uses old `int f()` declarations that become errors under C23 (GCC 15+ default). Only affects MLX, not our code.

---

## 18. Bump Map (procedural)

A bump map does not move the surface, it **tilts the normal**. Lighting uses the tilted normal, so the surface looks rough, while the silhouette and the shadows (which come from the geometry) stay exactly as they were.

The pattern comes from a formula of the hit point, not from an image: the program may only read the `.rt` file, so there is no XPM loading and no UV mapping. Working on the 3D point makes the same code work on all six shapes.

### 18.1 Height field and gradient
```
h(p) = sin(f·x) + sin(f·y) + sin(f·z)           f = BUMP_FREQUENCY
g    = (cos(f·x), cos(f·y), cos(f·z))           gradient of h, the constant f left out
```
`f` only sets how dense the bumps are (the pattern repeats every `2π/f` units) and it is already inside the cosines, so the gradient is used with unit amplitude and the strength is set separately (`k` below).

**Why a sum and not a product.** With `h = sin·sin·sin` the gradient vanishes wherever one of the sines is zero, so a surface lying there (a plane at a "bad" height) would stay completely flat. In the sum every term has its own cosine, so there are no flat spots on any surface.

### 18.2 Tilting the normal
Only the part of the gradient that lies **in** the surface can bend the normal; the part along the normal does not change the surface:
```
g_t = g - dot(g, n)·n                    part of g that lies in the surface
n'  = normalize(n - k·g_t)               k = object.bump in [0, 1]
```
The minus sign: if the height grows in some direction, the normal leans the opposite way. `k = 0` (the default after `ft_bzero`) leaves the object smooth; values around 0.3 - 0.5 look natural, 1 is very rough.

- A bumpy sphere keeps a perfectly round outline and an unchanged shadow; the highlight breaks up, because the specular term (§13) reads the tilted normal.
- In a `.rt` file the effect is switched on per object with a trailing token `bump:<number in [0, 1]>`; `checker:R,G,B` and `bump:` may both be present, in any order (`dispatch_bonus.c`).

**Known limitation:** the pattern is a function of the *world* position of the hit point (the checker of §15 too). When an object is moved (§22) the pattern stays where it was and the object slides through it. Evaluating the pattern at `p - object position` fixes this.

**Implementation:** `bump_gradient()`, `bump_normal()`, `apply_texture()` in `texture_bonus.c`; `bump` field in `t_object` (`types_bonus.h`); `BUMP_FREQUENCY` in `engine_settings_bonus.h`.

---

## 19. Cheaper Shadow Rays (bonus)

Per pixel there are three rays with two lights: one camera ray and one shadow ray per light. Shadow rays are two thirds of all rays, so they are where the savings are.

### 19.1 Skip the shadow ray on surfaces facing away
```
l = normalize(light.pos - hit.point)
dot(n, l) <= 0   →   diffuse = 0 and specular = 0, whatever the shadow ray finds
```
The diffuse factor is `max(0, dot)` (§10.2) and the specular term returns black in the same case (§13), so nothing can be added by this light. Skipping the shadow ray changes **no pixel**.
**Implementation:** `light_reaches()` in `lighting_bonus.c`

### 19.2 Any-hit instead of nearest-hit
The original test finds the **nearest** hit with `intersect_scene()` and then compares its `t` with the light distance. But
```
min(t over all objects) < dist     ⇔     there is some object with t < dist
```
so the shadow test can stop at the first blocker. `is_blocked()` loops over the objects, calls each shape's intersect function and returns `TRUE` at the first `t < dist`.

What it saves: points in shadow exit early; no nearest-hit bookkeeping; and above all **no texture work** (checker, bump with three `cosf` calls) on shadow rays, because `intersect_scene()` applied it to its winning hit. Points that are lit still have to test every object, since nothing is found. Real gains are measured, not assumed (they are modest on a plane-heavy scene).
**Implementation:** `is_blocked()`, `is_in_shadow()` in `shadow_bonus.c` (the mandatory `shadow.c` is filtered out of the bonus build).

---

## 20. Frame Rendering and Responsiveness (bonus)

Tracing a full 1280×720 frame takes tens of milliseconds even with threads, so the interactive part is built around never doing more work than needed.

### 20.1 Blocks
A frame can be drawn with a **block size** `step`: one ray per `step × step` block (cast through its top-left pixel), the whole block gets that color. `step = 1` is full quality; `step = 2` casts a quarter of the rays; the cost is proportional to `1 / step²`.
**Implementation:** `trace_pixel()`, `fill_block()`, `render_row()`, `render_rows()` in `render_bonus.c`

### 20.2 Threads
With `n` threads, thread `i` draws the block rows `i, i + n, i + 2n, ...`.
- **Interleaved rows** instead of `n` consecutive bands: the sky is cheap and the middle of the image is expensive, so bands would leave some threads idle. Interleaving gives every thread a similar share of everything.
- **No locks:** the scene and the camera are only read, and the threads write different rows of the image.
- The frame function **joins every thread before returning**, so the scene cannot change while a frame is being drawn (input handlers run on the main thread, between frames). If `pthread_create` fails, that job is drawn on the spot, so the frame is always complete.
- The garbage collector is **not thread-safe**, so no `gc_*` call is made from the render threads; the overlay text is built on the main thread, inside a per-frame gc scope.
- `T` steps the thread count through 1, 2, 4, 8, 12, so the speed-up is visible in the fps counter. Measured on a 6-core / 12-thread CPU: the gain is close to linear up to the physical cores and small beyond (two threads share one core).
**Implementation:** `render_threads()`, `cycle_threads()` in `thread_bonus.c`

### 20.3 The loop hook
MLX calls one function every loop turn (`mlx_loop_hook`). Key presses only set bits in `t_view.keys`; this hook does the work:
```
dt = min(now - last_turn, MAX_FRAME_DT)       seconds, capped so one slow frame cannot make the camera jump
apply the mouse look, walking and object movement for this dt
if something changed ("dirty"): draw a frame, otherwise sleep a moment
```
All speeds are in **units per second** and multiplied by `dt`, so the motion does not depend on how long a frame takes. A short `usleep` in idle turns keeps the loop from using a whole core. An expose event sets `dirty`, otherwise a window uncovered after another one would stay black.
**Implementation:** `loop_hook_bonus()`, `draw_frame()` in `loop_bonus.c`

### 20.4 Automatic quality
Three modes (`Q`): `full` (always `step = 1`), `low` (always `LOW_QUALITY_STEP`), `auto`. In `auto` the frame is drawn coarsely **only while something moves** (a key is held or the camera turns), and when the movement stops one more full quality frame is drawn. The block size is chosen to hit a target frame time:
```
full_us ← (3·full_us + frame_us·step²) / 4          estimate of the full quality frame time
step     = clamp( ceil( sqrt( full_us / TARGET_FRAME_US ) ), 1, MAX_BLOCK_STEP )
```
because `frame_us ≈ full_us / step²`. On a faster machine the block shrinks by itself; on a slower one it grows, so the movement stays smooth without a hand-tuned constant. The fps shown is `1e6 / average_us`, where while moving `average_us ← (7·average_us + frame_us) / 8` (smoothed, the raw value jumps with the scene) and while still it is the last frame.
**Implementation:** `pick_step()` in `loop_bonus.c`; `draw_overlay()`, `draw_text()` in `view_bonus.c` (the overlay is drawn **after** `mlx_put_image_to_window`, which would otherwise cover it)

### 20.5 What was observed
Development machine: Intel Core i5-10500 (6 cores, 12 threads), 12 render threads. The cost of a frame grows with the number of pixels: `frame ≈ k · width · height / step²`; a 4K window has nine times the pixels of a 1280×720 one.

| Window | Mode | Observed |
|---|---|---|
| small | any | about 200 fps |
| 1280×720 | `full` | 11 - 12 fps (about 85 ms per frame) |
| 1280×720 | `low`, or `auto` while moving (block 2) | about 40 fps (about 4× `full`, as `1 / step²` predicts) |
| 4K | `auto` while moving | 15 - 30 fps (the automatic mode takes a larger block to stay near the target frame time) |

The fps counter measures the render step only, not `mlx_put_image_to_window` nor the overlay, so at very large sizes the real frame rate is lower than the number shown. These are readings from one machine, not guarantees.

---

## 21. Camera Control (bonus)

### 21.1 Rotating a direction
Rodrigues' formula turns a vector `v` around a **unit** axis `a` by the angle `θ`:
```
v' = a·dot(a, v)  +  (v - a·dot(a, v))·cos θ  +  cross(a, v)·sin θ
```
The part along the axis stays, the rest turns in the plane around it.
- **Yaw** turns around the world's vertical axis `(0, 1, 0)`.
- **Pitch** turns around the camera's own right vector (§2), taken after the yaw.
- Sign convention (the camera basis is `right = cross(up, forward)`): positive yaw turns right, positive pitch looks down.
- The result is normalized every time, so float error cannot accumulate and shrink the direction.
- A pitch that would bring `|dir.y|` to `MAX_PITCH` (0.98, about 78° from the horizon) or more is ignored: the view cannot flip over the vertical.
**Implementation:** `rotate_around()`, `rotate_camera()` in `camera_bonus.c`

### 21.2 Mouse look (`M`)
```
d     = pointer - window center                (pixels)
yaw   = d.x · MOUSE_SENSITIVITY                (radians per pixel)
pitch = d.y · MOUSE_SENSITIVITY
if d != 0: rotate the camera, put the pointer back on the center
```
The pointer position is **read once per frame** instead of using motion events: during a slow frame many events pile up, and events that were generated before the pointer was put back on the center would be counted twice. While the look is on the cursor is hidden; when the window loses the keyboard focus (alt-tab) the pointer is given back. While the pointer moves, the automatic quality mode treats it as movement (§20.4).
**Implementation:** `turn_camera()`, `toggle_mouse_look()`, `focus_out_hook()` in `camera_turn_bonus.c`

### 21.3 Walking
```
direction = sum of forward / right of the held keys (W S A D)
position += normalize(direction) · MOVE_SPEED · dt
```
Normalizing keeps diagonals from being faster; opposite keys cancel (zero length, nothing happens).
**Implementation:** `key_direction()`, `update_camera()` in `loop_bonus.c`; `move_camera()` in `camera_bonus.c`

---

## 22. Selecting and Moving Objects and Lights (bonus)

Goal: show that the shadows really follow. There is **nothing to update** for that: nothing is cached, every frame traces the scene from scratch, so when an object or a light moves, the shadow rays change and so do the shadows. Only the controls had to be written. Rotation is deliberately not implemented; translation is enough to prove the scene is live.

- **Selection.** One integer `s`: `0` = nothing, `1..N` = the objects, `N+1..N+L` = the lights. `TAB` goes to `(s + 1) mod (N + L + 1)`. The overlay says what is selected (`selected: sphere 2`, `selected: light 1`); with nothing selected the movement keys do nothing.
- **One function for six shapes.** Every shape struct begins with its position vector (`center`, `point`, `apex`, `vertex`), so the address of the shape union is the address of that vector for every type: no `switch`, no table. (Keep the position as the first field of the shape structs; nothing but a comment protects this.) Lights simply use `light.pos`.
- **Direction, as seen from the camera:**
```
right/left   = ± camera right
ahead/back   = ± normalize(forward.x, 0, forward.z)        along the floor, not up or down
up/down      = ± (0, 1, 0)                                  world vertical
position    += normalize(sum) · OBJECT_SPEED · dt
```
`J L` move it left and right, `I K` away from and toward the camera, `U O` up and down; when the camera turns, the directions turn with it.
- **Keys.** Held keys are bits of `t_view.keys` (camera bits and object bits, defined in `events_bonus.h`). Two small tables, `camera_key_flag()` and `object_key_flag()`, sit behind one adapter `key_to_flag()`. On a Turkish keyboard the `I` key produces the dotless `ı` (keysym 697), so both codes are accepted.

| Key | Action |
|---|---|
| `W A S D` / arrows | walk |
| `M` | mouse look on / off |
| `TAB` | select the next object or light |
| `J L I K U O` | move the selected one |
| `Q` | quality mode (auto, low, full) |
| `T` | thread count |
| `F` / `H` | hide the overlay / the key help |
| `ESC` | quit |

**Implementation:** `move_selected()`, `next_selection()` in `object_bonus.c`; `object_direction()`, `move_selection()`, `select_next()` in `object_move_bonus.c`; `selection_text()` in `selection_bonus.c`; `key_to_flag()` in `keys_bonus.c`

---

## Pipeline Summary

```
pixel (x, y)
   → get_ndc()                → NDC [-1, 1]
   → get_viewport()            → viewport width/height (from FOV)
   → get_camera_vec()          → forward/right/up (from camera.dir)
   → generate_ray()             → t_ray (origin, normalized direction)
   → intersect_scene()          → nearest t_hit across all objects
        ├─ intersect_sphere()
        ├─ intersect_plane()
        ├─ intersect_cylinder()  (side + height + caps + normal)
        ├─ [bonus] wrap_cone / wrap_hyperboloid / wrap_paraboloid
        │           → *_to_quadric() → intersect_quadric()
        └─ [bonus] apply_texture() on the nearest hit only
                    ├─ checker_color() if obj.checker
                    └─ bump_normal()   if obj.bump > 0
   → calc_lighting()            → final t_color
        ├─ calc_ambient()        (once per scene)
        ├─ [bonus] light_reaches()  (per light: facing the light? then any-hit shadow ray)
        │      └─ is_in_shadow()    (mandatory: nearest hit; bonus: any hit, §19)
        ├─ calc_diffuse()        (per light that reaches the point)
        ├─ [bonus] calc_specular() (per light that reaches the point)
        └─ clamp_color()         (final [0,255] clamp)
```

Bonus frame (what calls the pipeline above):
```
mlx_loop_hook → loop_hook_bonus()
   → dt, mouse look, walking, moving the selected object/light      (§20.3, §21, §22)
   → if dirty: pick_step() → render_threads()                        (§20.4, §20.2)
        └─ n threads, thread i draws block rows i, i+n, ...          each block = one ray (§20.1)
   → mlx_put_image_to_window() → draw_overlay()   (fps, mode, threads, selection, key help)
```

## Project Structure Notes

- `math3d` split into a standalone static library (`libmath3d.a`, built via `math/Makefile`), reused from a prior project (fdf) and linked like `libft`.
- `t_ray`, `t_hit`, `t_camera_vectors`, `t_viewport`, `t_quadratic`, `t_cap_hit`, `t_intersect_func`, `t_bool`/`TRUE`/`FALSE` all live in `engine/engine.h` — kept out of the shared `types.h` to avoid coupling the parser to engine-only internals. Bonus-only engine types (`t_quadric`, `t_quadratic_coefs`) follow the same rule in `engine/engine_bonus.h`.
- `WIDTH`/`HEIGHT`/`EPSILON` live in `engine/engine_settings.h`, guarded with `#ifndef` so bonus code can override them without modifying mandatory files. Every bonus tunable (`SHININESS`, `SPECULAR_STRENGTH`, `CHECKER_SIZE`, `BUMP_FREQUENCY`, `MOVE_SPEED`, `OBJECT_SPEED`, `MOUSE_SENSITIVITY`, `MAX_PITCH`, thread and quality settings, overlay font and color) lives in `engine/engine_settings_bonus.h`.
- **Layers of the bonus code** (the dependency only goes downward): `events/` (keys, loop hook, mouse, moving things) and `render/` (blocks, threads, overlay, selection text) use `engine/`; `engine/` knows nothing about windows or keys. So `object_bonus.c` (works on a `t_scene` only) is in `engine/`, while `object_move_bonus.c` (reads `t_view`) is in `events/`.
- `t_view` (`render_bonus.h`) holds everything the loop needs between two frames: held key bits, `dirty`, overlay and quality settings, thread count, the selection, frame timing.
- Memory: the only allocations of the bonus loop are the overlay strings, taken from a garbage-collector scope that is opened and closed every frame, on the main thread.