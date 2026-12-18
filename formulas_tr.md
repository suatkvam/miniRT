# miniRT Motoru - Formüller ve Mimari

> Bu dosya `formulas.md`'nin Türkçe karşılığıdır. Kod blokları, fonksiyon ve dosya adları aynen bırakıldı.

## 1. Işın Denklemi

```
P(t) = origin + t * direction
```

- `origin`: ışının başlangıç noktası (`t_3D_vec`)
- `direction`: normalize edilmiş yön vektörü (`t_3D_vec`)
- `t`: ışın boyunca skaler uzaklık (`t_ray` içinde saklanmaz, kesişim testleri sırasında hesaplanır)

**Uygulama:** `ray.c` içinde `init_ray()`, `ray_at()`

---

## 2. Kamera Yerel Taban Vektörleri (forward, right, up)

```
forward = normalize(dir)
right   = normalize(cross(world_up, forward))
up      = cross(forward, right)
```

- `world_up` normalde `(0, 1, 0)`'dır.
- Uç durum: `forward` (neredeyse) `world_up`'a paralelse (`|dir.y| > 0.999`), çapraz çarpımın sıfır uzunlukta çıkmaması için `world_up` `(1, 0, 0)` ile değiştirilir. Test eşikle yapılan bir karşılaştırma olmalıdır: bir float üzerinde `== 0.999f` neredeyse hiç tetiklenmez, ve tam yukarı ya da aşağı bakan bir kamera (`dir = (0, 1, 0)`, parser bunu kabul eder) sıfır bir `right` vektörü alır ve görüntü bozulur.

**Uygulama:** `camera.c` içinde `get_camera_vec()`

---

## 3. Viewport Yüksekliği ve Genişliği (FOV'dan)

```
viewport_width  = 2 * tan(fov_in_radians / 2)
viewport_height = viewport_width * (HEIGHT / WIDTH)
```

- `.rt` dosyasındaki (ve subject'teki) FOV **yatay** görüş açısıdır, yani viewport'un genişliğini belirler; yükseklik pencerenin en-boy oranından gelir. Önceki sürüm açıyı yüksekliğe uyguluyordu (dikey FOV); bu, genişliği yüksekliğinden büyük bir pencerede dosyanın istediğinden daha geniş bir görüntü gösteriyordu. O sürüm için yazılmış sahneler artık daha dar bir görüş gösterir ve kameranın geri çekilmesi gerekebilir.
- `fov` kullanılmadan önce [1, 179] derece aralığına sınırlanır: `tan(90°)` sonsuzdur, `tan(0°)` görüntüyü çökertir.
- Kontrol: `fov = 90` iken viewport'un yarı genişliği tam 1'dir, yani kameranın 5 birim önünde görüntü pencere yüksekliğinden bağımsız olarak `x ∈ [-5, 5]` aralığını kapsar.

**Uygulama:** `camera.c` / `generate_ray.c` içinde `get_viewport_height()`, `get_viewport_width()`, `get_viewport()`

---

## 4. NDC (Normalize Edilmiş Cihaz Koordinatları)

```
ndc_x = (2 * (x + 0.5) / WIDTH)  - 1
ndc_y = 1 - (2 * (y + 0.5) / HEIGHT)
```

**Uygulama:** `generate_ray.c` içinde `get_ndc()`

---

## 5. Işın Üretimi (piksel → ışın)

```
viewport_point = camera.pos + forward
                 + right * (ndc.x * viewport_width  / 2)
                 + up    * (ndc.y * viewport_height / 2)

ray.origin    = camera.pos
ray.direction = normalize(viewport_point - camera.pos)
```

**Uygulama:** `generate_ray.c` içinde `generate_ray()`

---

## 6. Işın-Küre Kesişimi

```
oc = ray.origin - sphere.center
a = dot(ray.dir, ray.dir)
b = 2 * dot(ray.dir, oc)
c = dot(oc, oc) - radius²
discriminant = b² - 4ac
```

- `discriminant < 0` → kesişim yok
- en yakın geçerli kök: `t = (-b - sqrt(discriminant)) / (2a)`, `t < 0` reddedilir

Normal: `normalize(hit_point - sphere.center)`

**Uygulama:** `intersect_sphere.c`

---

## 7. Işın-Düzlem Kesişimi

```
denom = dot(ray.dir, normal)
if |denom| < EPSILON: paralel, kesişim yok

t = dot(plane.point - ray.origin, normal) / denom
```

`t < 0` reddedilir. Normal `plane.normal`'dır ve ışına çevrilir: `denom > 0` olduğunda (ışın normal boyunca ilerliyor, yani düzleme arkasından bakılıyor) normal ters çevrilir. Böylece düzlemin iki yüzü de doğru aydınlanır; bu olmadan, kameranın tarafındaki bir ışık arkasından görülen düzleme diffuse ışık vermiyor ve düzlem ambient renginde kalıyordu.

**Uygulama:** `intersect_plane.c`

---

## 8. Işın-Silindir Kesişimi

### 8.1 Dik bileşene ayırma
```
proj_len = dot(v, axis)
v_perp   = v - proj_len * axis
```
**Uygulama:** `intersect_cylinder_utils.c` içinde `get_perpendicular()` (bonus ikinci derece çözücü de bunu kullanır, bkz. §16)

### 8.2 Yan (sonsuz) yüzey
Küre ile aynı ikinci derece denklem biçimi, ham `oc`/`dir` yerine `oc_perp`/`dir_perp` kullanılır.
**Uygulama:** `intersect_cylinder_utils.c` içinde `calc_discriminant()`, `solve_t()`

### 8.3 Yükseklik sınırı kontrolü
```
height_along_axis = dot(hit_point - center, axis)
geçerli: -height/2 <= height_along_axis <= height/2
```
**Uygulama:** `intersect_cylinder_utils.c` içinde `is_within_height()`

### 8.4 Kapaklar (üst / alt diskler)
`radius` yarıçaplı bir diskle sınırlanmış düzlem kesişimi, hem `sign = +1` (üst) hem `sign = -1` (alt) için denenir; daha yakın geçerli kapak kazanır.
**Uygulama:** `cylinder_caps.c` içinde `intersect_cap()`, `intersect_caps()`

### 8.5 Yan yüzey normali
```
normal = normalize(get_perpendicular(hit_point - center, axis))
```
**Uygulama:** `cylinder_normal.c` içinde `get_cylinder_normal()`

### 8.6 Yan yüzey + kapakların birleştirilmesi
`intersect_cylinder()`, (yan yüzey, en yakın kapak) arasından geçerli `t`'si küçük olanı seçer.
**Uygulama:** `intersect_cylinder.c` içinde `intersect_cylinder()`

---

## 9. Sahne Dağıtıcısı (enum + fonksiyon işaretçisi dizisi)

42 Norm `switch`/`case` kullanımını yasaklar. Şekle özel her kesişim fonksiyonu ortak bir imzaya sarılır:
```
typedef t_bool (*t_intersect_func)(t_ray, t_object, t_hit *);
```
`t_obj_type` ile doğrudan indekslenen statik bir dizi doğru sarmalayıcıyı seçer, hiç koşul yoktur. `intersect_scene()` her objeyi tarar (`while`, `for` yok) ve en yakın geçerli çarpmayı tutar.

- Mandatory: `OBJ_SPHERE=0, OBJ_CYLINDER=1, OBJ_PLANE=2` → `obj_wrap[3]`
- Bonus: `OBJ_CONE=3, OBJ_HYPERBOLOID=4, OBJ_PARABOLOID=5` eklenir → `obj_wrap[OBJ_COUNT]`

**Dizi sırası enum sırasına eşit olmalıdır.** Eksik bir giriş `NULL` olur, çağırınca segfault verir.

Dizinin boyutu sahnedeki obje sayısı değil, obje **tiplerinin** sayısıdır. 50 küre ve 3 koni içeren bir sahne yine 6 girişli diziyi kullanır; `intersect_scene()` 53 kez döner.

**Uygulama:** `intersect.c` içinde `wrap_sphere/plane/cylinder()`, `get_intersect_func()`, `intersect_scene()` (bonus: `intersect_bonus.c`)

**`intersect_scene()`'in bonus sürümü:** `found` bayrağı yerine en yakın objenin **indeksini** tutar. Yüzey etkileri (damalı renk, bump normali, §15 ve §18) döngü bittikten sonra yalnızca kazanan çarpmaya **bir kez** uygulanır (`apply_texture()`); sonradan daha yakın bir obje tarafından ezilecek her aday için uygulanmaz. `get_intersect_func()` bonus derlemede dışarıya açıktır, çünkü `shadow_bonus.c` (§19) de kullanır.

---

## 10. Aydınlatma

### 10.1 Ambient
```
ambient.r = hit.color.r * ambient.ratio * (ambient.color.r / 255)
   (g, b için aynı)
```
Sahne başına bir kez, hiçbir ışıktan bağımsız uygulanır: "asla tam siyah olmayan" taban renk.
**Uygulama:** `ambient_lighting.c` içinde `calc_ambient()`

### 10.2 Diffuse (Lambert yansıması)
```
light_dir = normalize(light.pos - hit.point)
diffuse_factor = max(0, dot(hit.normal, light_dir))

result.r = hit.color.r * (light.color.r / 255) * light.brightness * diffuse_factor
   (g, b için aynı)
```
`dot(normal, light_dir)` yüzeyin ışığa ne kadar doğrudan baktığını ölçer: 1 = tam karşıdan, 0 = yan ya da ters. `max(0, ...)` (`maxf` ile) yüzeyin arkasındaki ışıklardan negatif katkı gelmesini önler.
**Uygulama:** `diffuse_lighting.c` içinde `calc_diffuse()`, matematik kütüphanesinde `maxf()`

### 10.3 Birleştirme ve sınırlama
```
result = ambient
her ışık için:
    gölgede değilse: result += diffuse(light)
result = clamp(result, 0, 255)
```
**Uygulama:** `lighting.c` içinde `calc_lighting()`, `clamp_color()`

---

## 11. Gölgeler

Çarpma noktasından her ışığa doğru ikinci bir ışın ("gölge ışını") atılır. Işığa ulaşmadan **önce** başka bir objeye çarparsa, o ışığın diffuse katkısı bu nokta için atlanır.

```
shadow_origin = hit.point + hit.normal * EPSILON   // kendi kendine kesişimi önler ("shadow acne")
light_dir     = normalize(light.pos - shadow_origin)
light_dist    = length(light.pos - shadow_origin)

shadow_ray = init_ray(shadow_origin, light_dir)
in_shadow = intersect_scene(shadow_ray, scene, &shadow_hit)
            VE shadow_hit.t < light_dist
```

**Neden `normal * EPSILON` kadar kaydırılır:** kayan nokta hatası, hesaplanan çarpma noktasını geldiği yüzeyin biraz *içine* koyabilir ve gölge ışını hemen kendi başlangıç objesiyle yeniden kesişir. Başlangıcı normal boyunca dışarı itmek bu yanlış sonucu önler.

**Uygulama:** `shadow.c` içinde `is_in_shadow()`, `calc_lighting()`'in ışık başına döngüsüne bağlıdır. Bonus derleme `shadow.c`'yi `shadow_bonus.c` ile değiştirir (any-hit, §19.2).

---

## 12. Dağıtım / Adaptör Deseni (genel not)

Fonksiyon işaretçisiyle dağıtım, dağıtılan her fonksiyonun aynı imzayı taşımasını gerektirir. Asıl fonksiyonlar farklıysa (örneğin `intersect_sphere(t_ray, t_sphere, t_hit*)` ile `intersect_plane(t_ray, t_plane, t_hit*)`), her durum için ortak arayüzü sunan ince bir **sarmalayıcı/adaptör** fonksiyon yazılır. Bu, başka yerlerde *Adapter Pattern* (OOP), dağıtım tabloları (işletim sistemi çekirdekleri, örneğin Linux `file_operations`), geri çağırmalar (GUI olay işleyicileri) ve karşılaştırıcı fonksiyonlar (`qsort`) olarak bilinen desenle aynıdır.

Bonus ikinci derece yüzeyler adaptör desenini **iki kez** kullanır (bkz. §16.7): şekil → `t_quadric`, sonra `t_object` → ortak dağıtıcı imzası.

---

# BONUS FORMÜLLERİ (tüm kod `*_bonus.c/h` dosyalarındadır)

## 13. Specular (Phong parlaması)

```
reflect_dir = 2 * dot(n, l) * n - l          (l = normalize(light.pos - hit.point))
view_dir    = normalize(cam_pos - hit.point)
spec        = powf(maxf(0, dot(view_dir, reflect_dir)), SHININESS)

result.rgb  = light.color * light.brightness * SPECULAR_STRENGTH * spec
```

- `reflect_dir`, `l`'nin yüzey normaline göre aynalanmış hâlidir (bilardo topunun duvardan sekmesi gibi). `vec3_mul` ile satır içi hesaplanır, ayrı bir `vec3_reflect` yoktur.
- Parlama **ışığın** rengini alır (objenin değil), bu yüzden beyaz bir ışıltı gibi görünür.
- `dot(n, l) <= 0` olduğunda atlanır (siyah döner): yüzey ışığa arkasını dönmüştür.
- Engellenmeyen her ışık için, son sınırlamadan önce eklenir.

**Uygulama:** `specular_lighting_bonus.c` içinde `calc_specular()`, `lighting_bonus.c` içindeki `calc_lighting()`'ten çağrılır

---

## 14. Renkli / Çoklu Işık

Diffuse zaten `light.color / 255` ile çarpılıyor, yani renkli ışıklar için ek bir matematik gerekmez. Birden çok ışık = `scene->light[]` üzerinde döngü; her ışığın kendi gölge testi vardır, katkıları toplanır ve toplam [0, 255] aralığına sınırlanır.

---

## 15. Dama Deseni

```
q = floor((p.x + 0.001) / S) + floor(p.y / S) + floor(p.z / S)     (S = CHECKER_SIZE)
(q & 1) == 0 ise → obje rengi, değilse → checker_color
```

- `% 2` yerine `& 1`: C'de `%` negatif sayıların işaretini korur (`-3 % 2 == -1`), bu yüzden negatif koordinatlarda `== 1` karşılaştırmaları başarısız olur. `& 1` ikiye tümleyen gösterimde çalışır.
- x'e eklenen `+ 0.001`, bir düzlem tam bir hücre sınırında durduğunda titremeyi önler.
- Yalnızca `checker = 1` olan objeler desenlenir. Obje dizisi sıfırlanmış olmalıdır (`ft_bzero`), yoksa ayarlanmamış objelerin `checker` alanı çöp bellekten gelir ve her şey dama olur.
- Bir `.rt` dosyasında desen, obje satırının sonuna eklenen `checker:R,G,B` token'ıyla (ikinci renk) objeye özel açılır; `dispatch_bonus.c` işler.

**Uygulama:** `checker_bonus.c` içinde `checker_color()`, en yakın çarpmaya `apply_texture()` (`texture_bonus.c`) ile uygulanır (§9, §18)

---

## 16. İkinci Derece Yüzeyler: Koni / Hiperboloid / Paraboloid

### 16.1 Üç yerine neden tek genel çözücü

Subject en az bir ikinci derece obje ister. Üçü de **dönel yüzeydir**: 2B bir eğri `r(s)` ("`s` yüksekliğindeki yarıçap") bir eksen etrafında 360° döndürülür.

| Şekil | Döndürülen eğri | r(s)² |
|---|---|---|
| Silindir (mandatory) | eksene paralel doğru | `r²` (sabit) |
| Koni | eksenle açı yapan doğru | `k²·s²` |
| Hiperboloid (tek yüzeyli) | hiperbol | `r0² + slope²·s²` |
| Paraboloid | parabol | `k·s` |

Yukarıdaki her `r(s)²`, tek bir polinoma uyar: `A·s² + B·s + C`. Yani tek bir çözücü üçünü de halleder; her şekil yalnızca kendi `A, B, C` değerlerini ve yükseklik aralığını verir. Yeni bir şekil eklemek = küçük bir dönüştürücü fonksiyon, yeni matematik yok. Özel durumlar kendiliğinden çıkar: `slope = 0` olan hiperboloid silindirdir, `r0 = 0` olan koni olur.

### 16.2 Yüzey denklemi

`origin` noktasından geçen, birim yönlü `v` ekseni. Herhangi bir `P` noktası için:
```
w      = P - origin
s      = dot(w, v)          P'nin eksen boyunca yüksekliği
q_perp = w - s·v            P'nin eksenden yana uzaklığı (vektör)
```
`P`, eksene uzaklığı o yükseklikteki yarıçapa eşit olduğunda yüzeydedir:
```
|q_perp|² = A·s² + B·s + C
```

### 16.3 Işını yerine koymak → a, b, c

Işın: `P(t) = O + t·D`. Hem `D`'yi hem başlangıç ofsetini "eksen boyunca" ve "dik" kısımlara ayır:
```
w0     = O - origin
dv     = dot(D, v)          t başına yükseklik ne kadar değişiyor
wv     = dot(w0, v)         t = 0'daki yükseklik
D_perp = D - dv·v
w_perp = w0 - wv·v

s(t)      = wv + t·dv
q_perp(t) = w_perp + t·D_perp
```
Yüzey denkleminde yerine koy, hepsini sola topla, `t`'nin kuvvetine göre grupla:
```
a = |D_perp|²              - A·dv²
b = 2·dot(D_perp, w_perp)  - 2·A·dv·wv - B·dv
c = |w_perp|²              - A·wv²     - B·wv   - C
```
Sol sütun `|q_perp(t)|²`'den, sağ sütun `A·s(t)² + B·s(t) + C`'den gelir.
`A = B = 0, C = r²` ile bu tam olarak silindirin denklemidir (§8.2).

**Uygulama:** `calc_coefficients()` (static). `w` yeniden kullanılır (önce `w0`, sonra `w_perp`), Norm'un 5 değişken sınırında kalmak için. `t_quadratic_coefs {a, b, c}` döner (mandatory `t_quadratic`'ten ayrıdır, onda `c` alanı yoktur).

### 16.4 t için çözüm

- **`|a| < EPSILON` → doğrusal durum.** İkinci derece formülü `2a`'ya böler, o yüzden kullanılamaz. Denklem `b·t + c = 0`'a iner → `t = -c / b` (`|b| < EPSILON` ise de çarpma yok). Işın koninin yan doğrusuna paralel olduğunda ya da, sık görülen durumda, paraboloidin eksenine paralel olduğunda (`A = 0`, `D_perp = 0`) olur; örneğin kamera paraboloidin içine doğru baktığında. Silindirden (eksene paralel ışın yan yüzeye hiç çarpmaz) farklı olarak burada ışın yine de çarpabilir, yani FALSE dönmek yanlış olur.
  **Uygulama:** `solve_linear()` (static)
- Değilse `disc = b² - 4ac`, `disc < 0` → ıska.
- İki kökü `t0, t1` hesapla, **`t0 <= t1` olacak şekilde yer değiştir** (`a` koni ve hiperboloidde negatif olabilir, bu sırayı tersine çevirir).
- **İki kökü de dene**, küçük olandan başlayarak. Aralık kontrolünü geçen ilki kazanır. Yalnızca yakın kök yetmez: sonsuz koni denklemi tepede birleşen *iki* aynalı koniyi anlatır, yakın kök ayna yarıya (ya da yüksekliğin dışına) düşebilir, uzak kök ise gerçek görünür yüzeydir.
  **Uygulama:** `solve_quadric()`

### 16.5 Aralık kontrolü (s_min / s_max)

Denklem tek başına **sonsuz uzunlukta** bir yüzey anlatır. `s_min` / `s_max` onu sonlu şekle keser: şeklin eksen üzerinde başladığı ve bittiği yükseklikler. Bir kök yalnızca şu durumda geçerlidir:
```
t > EPSILON                                   (ışının önünde)
s_min <= dot(ray_at(t) - origin, v) <= s_max  (yüzeyin tutulan kısmında)
```
Silindirin `is_within_height()` kontrolüyle (§8.3) aynı fikir, ama her şekil kendi aralığını verir.

**Uygulama:** `in_range()` (static)

### 16.6 Normal

`F = |q_perp|² - A·s² - B·s - C`'nin gradyanı (yarılanıp normalize edilir):
```
normal = normalize(q_perp - (A·s + B/2)·v)
dot(normal, D) > 0 ise: normal = -normal
```
- `q_perp` eksenden dosdoğru dışarı ("dışa") bakar; ikinci terim, yarıçap yükseklikle değiştiği için onu eksen boyunca eğer. `A = B = 0` ile silindir normaline iner (§8.5).
- Çevirme: normal ışınla aynı yöne bakıyorsa yüzeyin içine bakıyoruz demektir (örneğin açık bir koninin içine). Çevirmek aydınlatmayı doğru tutar.

**Uygulama:** `quadric_normal()`

### 16.7 Şekil parametreleri (dönüştürücüler)

Her dönüştürücü bir `t_quadric` doldurur (`origin, axis, qa, qb, qc, s_min, s_max, color`). `s = dot(w, v)` birim eksen varsaydığı için eksen burada normalize edilir.

| Şekil | origin | qa (A) | qb (B) | qc (C) | s_min | s_max |
|---|---|---|---|---|---|---|
| Koni | tepe | `k²`, `k = (d/2)/h` | 0 | 0 | 0 | h |
| Hiperboloid | merkez | `slope²` | 0 | `r0²`, `r0 = d/2` | `-h/2` | `h/2` |
| Paraboloid | tepe noktası | 0 | `(d/2)²/h` | 0 | 0 | h |

- **Koni:** tepe `s = 0`'da, yarıçap `s = h`'de `d/2`'ye doğrusal büyür.
- **Hiperboloid:** `d` = boğaz (en dar) çap, `s = 0`'da; `slope` = ne kadar hızlı genişlediği (merkezden uzakta bu eğimli bir koni gibi davranır). Simetriktir, yani `s_min = -s_max`. Örnek: `d = 2, slope = 1, h = 4` → boğazda r = 1, uçlarda (s = ±2) r = √5 ≈ 2,24.
- **Paraboloid:** tepe `s = 0`'da, yarıçap `s = h`'de `d/2`'ye ulaşır.
- `powf(k, 2)` yerine `k * k` kullanılır: tek çarpma, genel bir fonksiyon çağrısına karşı (piksel × obje başına önemlidir; mandatory derlemede `-O` bayrağı yoktur).
- `h <= 0` sıfıra bölme yapar → parser bunu reddetmelidir.
- Şekiller **açıktır** (kapak yok).

**Uygulama:** `quadric_shapes_bonus.c` içinde `cone_to_quadric()`, `hyperboloid_to_quadric()`, `paraboloid_to_quadric()`

### 16.8 Bağlama (iki katmanlı adaptör)

```
obj_wrap[OBJ_CONE] → wrap_cone(ray, obj, hit)
                       → cone_to_quadric(obj.shape.cone)     şekil → t_quadric
                       → intersect_quadric(ray, quadric, hit)
                            ├─ solve_quadric()      → t
                            ├─ ray_at()             → hit->point
                            ├─ quadric_normal()     → hit->normal
                            └─ quadric.color        → hit->color
```
Renk `t_quadric` içinde taşınır, bu yüzden sarmalayıcılar tek satırlıktır; mandatory `wrap_sphere()` ile aynı desen.

**Uygulama:** `wrap_quadrics_bonus.c` içinde `intersect_quadric()`, `wrap_cone()`, `wrap_hyperboloid()`, `wrap_paraboloid()`; prototipler `engine_bonus.h`'de

### 16.9 Dosya düzeni (Norm: dosya başına ≤ 5 fonksiyon)

| Dosya | Fonksiyonlar |
|---|---|
| `quadrics_bonus.c` | `calc_coefficients`*, `in_range`*, `solve_linear`*, `solve_quadric`, `quadric_normal` |
| `quadric_shapes_bonus.c` | `cone_to_quadric`, `hyperboloid_to_quadric`, `paraboloid_to_quadric` |
| `wrap_quadrics_bonus.c` | `intersect_quadric`, `wrap_cone`, `wrap_hyperboloid`, `wrap_paraboloid` |

`*` = static, header'da yok.

`t_quadric` ve `t_quadratic_coefs` `engine_bonus.h`'de durur (motorun iç yapısı, parser görmez). Sahne yapıları `t_cone`, `t_hyperboloid`, `t_paraboloid` ve `t_shape` union alanları `types_bonus.h`'dedir (parser doldurur).

### 16.10 Doğrulama testi (koni)

Tepe (0,0,0), eksen (0,1,0), d = 2, h = 2 (`k = 0,5`, `A = 0,25`). Işın (0,1,-5)'ten, yön (0,0,1):
```
w0 = (0,1,-5)   dv = 0   wv = 1   D_perp = (0,0,1)   w_perp = (0,0,-5)
a = 1   b = -10   c = 25 - 0,25 = 24,75
disc = 100 - 99 = 1   →   t0 = (10 - 1) / 2 = 4,5
çarpma = (0,1,-0,5), s = 1 ∈ [0, 2]  ✓
```
1 yüksekliğinde koninin yarıçapı `0,5`'tir, yani ışın `z = -0,5`'te çarpmalı → `t = 4,5`.

**.rt biçimleri:** `co apex axis d h RGB`, `hy center axis d slope h RGB`, `pa vertex axis d h RGB`

---

## 17. Bonus Derleme Yalıtımı

- `types_bonus.h` (guard `TYPES_BONUS_H` + `# define TYPES_H`) `-include` ile her bonus nesneye zorla eklenir; `types.h`'nin yerini alır.
- Bonus nesneler `obj_bonus/` klasörüne gider; mandatory `intersect.c` / `lighting.c` / `shadow.c` / `dispatch.c` / `parse_objects.c` filtrelenir ve `_bonus` sürümleriyle değiştirilir.
- Mandatory dosyalar `*_bonus.h` içermez. Yalnızca bonus özellikler (`pthread`, `usleep`, `sysconf`, yazı tipi ve fare kodu) `*_bonus.c` dosyalarında yaşar.
- `make` ve `make bonus` aynı binary adını üretir. Her derleme bir **işaret dosyası** (`obj/.linked`, `obj_bonus/.linked`) üzerinden bağlanır ve diğerinin işaretini siler. Bu yüzden birinden diğerine geçmek yeniden bağlar (nesneler zaten günceldir, yalnızca bağlama adımı çalışır), aynı hedefi iki kez çalıştırmak ise hiçbir şeyi yeniden bağlamaz ("Nothing to be done").
- Header değişiklikleri: derleme `-MMD -MP` kullanır ve üretilen `.d` dosyalarını `-include` eder, yani bir nesne, içerdiği bir header değişince yeniden derlenir (değişen bir yapı düzeni, örneğin `t_object`, aksi halde çalışma zamanında çöken eski nesneler bırakıyordu).
- `-pthread` yalnızca bonus bayraklarındadır, optimizasyon bayrağı da öyle. `math/Makefile` `-O2`'siz kalır, yani mandatory kütüphane düz şekilde derlenir.

### Makefile'da MiniLibX
- Varlığı `mlx/` klasörüne değil `mlx/Makefile`'a bakılarak kontrol edilir (boş bir klasör indirmeyi atlamamalı ya da `clean`'i bozmamalı).
- İndirme `curl -f` kullanır (HTTP hataları başarısızlık sayılır), arşiv açılmadan önce `gzip -t` ile doğrulanır, elle konmuş bir `minilibx-linux.tgz` varsa o kullanılır. Her başarısızlıkta: yarım dosyalar silinir, anlaşılır mesaj verilir, `exit 1`.
- MLX `CC="$(CC) -std=gnu17"` ile derlenir: minilibx eski `int f()` bildirimleri kullanır, bunlar C23'te (GCC 15+ varsayılanı) hata olur. Yalnızca MLX'i etkiler, bizim kodumuzu değil.

---

## 18. Bump Map (prosedürel)

Bump map yüzeyi hareket ettirmez, **normali eğer**. Aydınlatma eğilmiş normali kullanır, yani yüzey pürüzlü görünür; siluet ve gölgeler (geometriden geldikleri için) ise olduğu gibi kalır.

Desen bir görselden değil, çarpma noktasının bir formülünden gelir: program yalnızca `.rt` dosyasını okuyabilir, yani XPM yükleme ve UV eşleme yok. 3B noktayla çalışmak aynı kodun altı şekilde de çalışmasını sağlar.

### 18.1 Yükseklik alanı ve gradyan
```
h(p) = sin(f·x) + sin(f·y) + sin(f·z)           f = BUMP_FREQUENCY
g    = (cos(f·x), cos(f·y), cos(f·z))           h'nin gradyanı, sabit f atılmış
```
`f` yalnızca tümseklerin ne kadar sık olduğunu belirler (desen her `2π/f` birimde tekrarlar) ve zaten kosinüslerin içindedir; bu yüzden gradyan birim genlikle kullanılır ve şiddet ayrıca (aşağıdaki `k`) verilir.

**Neden çarpım değil toplam.** `h = sin·sin·sin` olsaydı, sinüslerden biri sıfır olan yerde gradyan da sıfırlanırdı; öyle bir yükseklikte duran bir yüzey (bir "uygunsuz" yükseklikteki düzlem) tamamen düz kalırdı. Toplamda her terimin kendi kosinüsü olduğu için hiçbir yüzeyde düz nokta yoktur.

### 18.2 Normali eğmek
Normali yalnızca gradyanın yüzeyin **içinde** kalan kısmı bükebilir; normal boyunca olan kısım yüzeyi değiştirmez:
```
g_t = g - dot(g, n)·n                    g'nin yüzeyde kalan kısmı
n'  = normalize(n - k·g_t)               k = object.bump, [0, 1] aralığında
```
Eksi işaret: yükseklik bir yönde artıyorsa normal ters yöne yatar. `k = 0` (`ft_bzero` sonrası varsayılan) objeyi pürüzsüz bırakır; 0,3 - 0,5 civarı doğal görünür, 1 çok pürüzlüdür.

- Bump'lı bir kürenin dış hattı tam yuvarlak ve gölgesi aynı kalır; specular (§13) eğilmiş normali okuduğu için parlama noktası parçalanır.
- Bir `.rt` dosyasında etki, obje satırının sonuna eklenen `bump:<[0, 1] aralığında sayı>` token'ıyla objeye özel açılır; `checker:R,G,B` ve `bump:` birlikte, herhangi bir sırada bulunabilir (`dispatch_bonus.c`).

**Bilinen sınırlama:** desen çarpma noktasının *dünya* konumunun fonksiyonudur (§15'teki dama da öyle). Bir obje taşındığında (§22) desen yerinde kalır ve obje desenin içinden kayar. Deseni `p - object position` noktasında hesaplamak bunu giderir.

**Uygulama:** `texture_bonus.c` içinde `bump_gradient()`, `bump_normal()`, `apply_texture()`; `t_object` içinde `bump` alanı (`types_bonus.h`); `engine_settings_bonus.h` içinde `BUMP_FREQUENCY`.

---

## 19. Daha Ucuz Gölge Işınları (bonus)

İki ışıklı bir sahnede piksel başına üç ışın vardır: bir kamera ışını ve ışık başına bir gölge ışını. Gölge ışınları tüm ışınların üçte ikisidir, yani kazanç buradadır.

### 19.1 Arkasını dönmüş yüzeylerde gölge ışınını atla
```
l = normalize(light.pos - hit.point)
dot(n, l) <= 0   →   gölge ışını ne bulursa bulsun diffuse = 0 ve specular = 0
```
Diffuse çarpanı `max(0, dot)`'tur (§10.2) ve specular terimi de aynı durumda siyah döner (§13), yani bu ışık hiçbir şey ekleyemez. Gölge ışınını atlamak **hiçbir pikseli değiştirmez**.
**Uygulama:** `lighting_bonus.c` içinde `light_reaches()`

### 19.2 En yakın çarpma yerine herhangi bir çarpma (any-hit)
Özgün test `intersect_scene()` ile **en yakın** çarpmayı bulur, sonra onun `t`'sini ışık uzaklığıyla karşılaştırır. Ama
```
min(tüm objelerdeki t) < dist     ⇔     t < dist olan bir obje var
```
yani gölge testi ilk engelde durabilir. `is_blocked()` objeleri tarar, her şeklin kesişim fonksiyonunu çağırır ve ilk `t < dist` bulduğunda `TRUE` döner.

Neyi kazandırır: gölgedeki noktalar erken çıkar; en yakını bulma kayıtları yoktur; en önemlisi gölge ışınlarında **doku işi yoktur** (damalı renk, üç `cosf` çağrısı olan bump), çünkü `intersect_scene()` bunu kazanan çarpmasına uygulardı. Aydınlık noktalar hâlâ her objeyi test etmek zorundadır, çünkü hiçbir şey bulunamaz. Gerçek kazançlar varsayılmaz, ölçülür (düzlemin ağır bastığı sahnede mütevazıdır).
**Uygulama:** `shadow_bonus.c` içinde `is_blocked()`, `is_in_shadow()` (mandatory `shadow.c` bonus derlemeden filtrelenir).

---

## 20. Kare Çizimi ve Tepkisellik (bonus)

Tam bir 1280×720 kareyi izlemek thread'lerle bile onlarca milisaniye sürer; bu yüzden etkileşimli kısım, gerekenden fazla iş yapmamak üzerine kuruldu.

### 20.1 Bloklar
Bir kare **blok boyutu** `step` ile çizilebilir: her `step × step` blok için bir ışın (sol üst pikselinden atılır), bloğun tamamı o rengi alır. `step = 1` tam kalitedir; `step = 2` ışınların dörtte birini atar; maliyet `1 / step²` ile orantılıdır.
**Uygulama:** `render_bonus.c` içinde `trace_pixel()`, `fill_block()`, `render_row()`, `render_rows()`

### 20.2 Thread'ler
`n` thread ile, thread `i` `i, i + n, i + 2n, ...` blok satırlarını çizer.
- `n` ardışık şerit yerine **iç içe geçmiş satırlar**: gökyüzü ucuz, görüntünün ortası pahalıdır; şeritler bazı thread'leri boşta bırakırdı. İç içe geçmek her thread'e her yerden benzer bir pay verir.
- **Kilit yok:** sahne ve kamera yalnızca okunur, thread'ler görüntünün farklı satırlarına yazar.
- Kare fonksiyonu dönmeden önce **her thread'i bekler** (`join`), yani bir kare çizilirken sahne değişemez (girdi işleyicileri ana thread'de, kareler arasında çalışır). `pthread_create` başarısız olursa o işin satırları olduğu yerde çizilir, yani kare her zaman tamamdır.
- Çöp toplayıcı (garbage collector) **thread-safe değildir**, bu yüzden çizim thread'lerinden hiçbir `gc_*` çağrısı yapılmaz; overlay yazısı ana thread'de, her karede açılan bir gc scope'unun içinde üretilir.
- `T`, thread sayısını 1, 2, 4, 8, 12 değerleri arasında gezdirir, böylece hız artışı fps sayacında görünür. 6 çekirdekli / 12 thread'li bir işlemcide ölçüldü: kazanç fiziksel çekirdek sayısına kadar doğrusala yakın, sonrasında küçük (iki thread aynı çekirdeği paylaşır).
**Uygulama:** `thread_bonus.c` içinde `render_threads()`, `cycle_threads()`

### 20.3 Döngü kancası
MLX her döngü turunda bir fonksiyon çağırır (`mlx_loop_hook`). Tuş basışları yalnızca `t_view.keys` içindeki bitleri ayarlar; işi bu kanca yapar:
```
dt = min(şimdi - önceki_tur, MAX_FRAME_DT)       saniye; tek bir yavaş kare kamerayı sıçratmasın diye sınırlı
bu dt için fare bakışını, yürümeyi ve nesne hareketini uygula
bir şey değiştiyse ("dirty"): kare çiz, değilse kısa bir süre uyu
```
Tüm hızlar **saniyedeki birim** cinsindendir ve `dt` ile çarpılır, yani hareket bir karenin ne kadar sürdüğüne bağlı değildir. Boşta turlardaki kısa `usleep`, döngünün bütün bir çekirdeği kullanmasını önler. Bir expose olayı `dirty`'yi ayarlar, yoksa başka bir pencerenin altından çıkan pencere siyah kalırdı.
**Uygulama:** `loop_bonus.c` içinde `loop_hook_bonus()`, `draw_frame()`

### 20.4 Otomatik kalite
Üç mod (`Q`): `full` (hep `step = 1`), `low` (hep `LOW_QUALITY_STEP`), `auto`. `auto`'da kare **yalnızca bir şey hareket ederken** (bir tuş basılıyken ya da kamera dönerken) kaba çizilir ve hareket durunca bir tam kalite kare daha çizilir. Blok boyutu, hedef kare süresini tutturmak için seçilir:
```
full_us ← (3·full_us + frame_us·step²) / 4          tam kalite kare süresi tahmini
step     = clamp( ceil( sqrt( full_us / TARGET_FRAME_US ) ), 1, MAX_BLOCK_STEP )
```
çünkü `frame_us ≈ full_us / step²`. Daha hızlı bir makinede blok kendiliğinden küçülür, daha yavaşta büyür; yani hareket elle ayarlanmış bir sabit olmadan akıcı kalır. Gösterilen fps `1e6 / average_us`'tur; hareket sırasında `average_us ← (7·average_us + frame_us) / 8` (yumuşatılmış, çünkü ham değer sahneyle oynar), dururken son karenin değeridir.
**Uygulama:** `loop_bonus.c` içinde `pick_step()`; `view_bonus.c` içinde `draw_overlay()`, `draw_text()` (overlay, `mlx_put_image_to_window`'dan **sonra** çizilir, yoksa onu kapatırdı)

### 20.5 Gözlenenler
Geliştirme makinesi: Intel Core i5-10500 (6 çekirdek, 12 thread), 12 çizim thread'i. Bir karenin maliyeti piksel sayısıyla büyür: `frame ≈ k · genişlik · yükseklik / step²`; 4K bir pencere 1280×720'nin dokuz katı piksele sahiptir.

| Pencere | Mod | Gözlenen |
|---|---|---|
| küçük | herhangi | yaklaşık 200 fps |
| 1280×720 | `full` | 11 - 12 fps (kare başına yaklaşık 85 ms) |
| 1280×720 | `low`, ya da hareket sırasında `auto` (blok 2) | yaklaşık 40 fps (`full`'ün yaklaşık 4 katı, `1 / step²` kuralının öngördüğü gibi) |
| 4K | hareket sırasında `auto` | 15 - 30 fps (otomatik mod hedef kare süresine yakın kalmak için daha büyük blok alır) |

Fps sayacı yalnızca çizim adımını ölçer; `mlx_put_image_to_window` ve overlay dahil değildir, yani çok büyük boyutlarda gerçek kare hızı gösterilen sayıdan düşüktür. Bunlar tek bir makineden okumalardır, garanti değildir.

---

## 21. Kamera Kontrolü (bonus)

### 21.1 Bir yönü döndürmek
Rodrigues formülü, bir `v` vektörünü **birim** bir `a` ekseni etrafında `θ` açısı kadar döndürür:
```
v' = a·dot(a, v)  +  (v - a·dot(a, v))·cos θ  +  cross(a, v)·sin θ
```
Eksen boyunca olan kısım kalır, geri kalanı eksenin etrafındaki düzlemde döner.
- **Yaw** (yatay dönüş) dünyanın dikey ekseni `(0, 1, 0)` etrafında döner.
- **Pitch** (dikey dönüş), yaw'dan sonra alınan kameranın kendi sağ vektörü (§2) etrafında döner.
- İşaret kuralı (kamera tabanı `right = cross(up, forward)`): pozitif yaw sağa döndürür, pozitif pitch aşağı baktırır.
- Sonuç her seferinde normalize edilir, böylece kayan nokta hatası birikip yönün uzunluğunu küçültemez.
- `|dir.y|`'yi `MAX_PITCH`'e (0,98, ufuktan yaklaşık 78°) ya da üstüne getirecek bir pitch yok sayılır: görüş dikeyin üzerinden ters dönemez.
**Uygulama:** `camera_bonus.c` içinde `rotate_around()`, `rotate_camera()`

### 21.2 Fare bakışı (`M`)
```
d     = imleç - pencere merkezi                (piksel)
yaw   = d.x · MOUSE_SENSITIVITY                (piksel başına radyan)
pitch = d.y · MOUSE_SENSITIVITY
d != 0 ise: kamerayı döndür, imleci merkeze geri koy
```
İmlecin konumu hareket olayları yerine **kare başına bir kez okunur**: yavaş bir karede çok sayıda olay birikir ve imleç merkeze geri konmadan önce üretilmiş olaylar iki kez sayılırdı. Bakış açıkken imleç gizlidir; pencere klavye odağını kaybettiğinde (alt-tab) imleç geri verilir. İmleç hareket ederken otomatik kalite modu bunu hareket sayar (§20.4).
**Uygulama:** `camera_turn_bonus.c` içinde `turn_camera()`, `toggle_mouse_look()`, `focus_out_hook()`

### 21.3 Yürümek
```
direction = basılı tuşların forward / right toplamı (W S A D)
position += normalize(direction) · MOVE_SPEED · dt
```
Normalize etmek çaprazların daha hızlı olmasını önler; zıt tuşlar birbirini iptal eder (sıfır uzunluk, hiçbir şey olmaz).
**Uygulama:** `loop_bonus.c` içinde `key_direction()`, `update_camera()`; `camera_bonus.c` içinde `move_camera()`

---

## 22. Obje ve Işık Seçme ve Taşıma (bonus)

Amaç: gölgelerin gerçekten takip ettiğini göstermek. Bunun için **güncellenecek hiçbir şey yoktur**: hiçbir şey önbelleğe alınmaz, her kare sahneyi baştan izler; bir obje ya da ışık hareket edince gölge ışınları, dolayısıyla gölgeler de değişir. Yalnızca kontrollerin yazılması gerekti. Döndürme bilerek yapılmadı; sahnenin canlı olduğunu kanıtlamak için taşıma yeterlidir.

- **Seçim.** Tek bir tamsayı `s`: `0` = hiçbir şey, `1..N` = objeler, `N+1..N+L` = ışıklar. `TAB`, `(s + 1) mod (N + L + 1)` değerine geçer. Overlay neyin seçili olduğunu yazar (`selected: sphere 2`, `selected: light 1`); hiçbir şey seçili değilken hareket tuşları bir şey yapmaz.
- **Altı şekil için tek fonksiyon.** Her şekil yapısı konum vektörüyle başlar (`center`, `point`, `apex`, `vertex`); yani shape union'ının adresi her tip için o vektörün adresidir: `switch` yok, tablo yok. (Konumu şekil yapılarının ilk alanı olarak tut; bunu bir yorumdan başka hiçbir şey korumaz.) Işıklar basitçe `light.pos` kullanır.
- **Yön, kameradan görüldüğü gibi:**
```
sağ/sol      = ± kamera right
ileri/geri   = ± normalize(forward.x, 0, forward.z)        zemin boyunca, yukarı ya da aşağı değil
yukarı/aşağı = ± (0, 1, 0)                                  dünya dikeyi
position    += normalize(toplam) · OBJECT_SPEED · dt
```
`J L` sola ve sağa, `I K` kameradan uzağa ve kameraya doğru, `U O` yukarı ve aşağı taşır; kamera döndüğünde yönler de onunla döner.
- **Tuşlar.** Basılı tuşlar `t_view.keys` içindeki bitlerdir (kamera bitleri ve obje bitleri, `events_bonus.h`'de tanımlıdır). İki küçük tablo, `camera_key_flag()` ve `object_key_flag()`, tek bir adaptör `key_to_flag()` arkasında durur. Türkçe klavyede `I` tuşu noktasız `ı` üretir (keysym 697), bu yüzden iki kod da kabul edilir.

| Tuş | İş |
|---|---|
| `W A S D` / oklar | yürü |
| `M` | fare bakışını aç / kapat |
| `TAB` | sıradaki obje ya da ışığı seç |
| `J L I K U O` | seçili olanı taşı |
| `Q` | kalite modu (auto, low, full) |
| `T` | thread sayısı |
| `F` / `H` | overlay'i / tuş yardımını gizle |
| `ESC` | çık |

**Uygulama:** `object_bonus.c` içinde `move_selected()`, `next_selection()`; `object_move_bonus.c` içinde `object_direction()`, `move_selection()`, `select_next()`; `selection_bonus.c` içinde `selection_text()`; `keys_bonus.c` içinde `key_to_flag()`

---

## Akış Özeti

```
piksel (x, y)
   → get_ndc()                → NDC [-1, 1]
   → get_viewport()            → viewport genişlik/yükseklik (FOV'dan)
   → get_camera_vec()          → forward/right/up (camera.dir'den)
   → generate_ray()             → t_ray (başlangıç, normalize yön)
   → intersect_scene()          → tüm objeler arasında en yakın t_hit
        ├─ intersect_sphere()
        ├─ intersect_plane()
        ├─ intersect_cylinder()  (yan + yükseklik + kapaklar + normal)
        ├─ [bonus] wrap_cone / wrap_hyperboloid / wrap_paraboloid
        │           → *_to_quadric() → intersect_quadric()
        └─ [bonus] yalnızca en yakın çarpmaya apply_texture()
                    ├─ checker_color() obj.checker ise
                    └─ bump_normal()   obj.bump > 0 ise
   → calc_lighting()            → son t_color
        ├─ calc_ambient()        (sahne başına bir kez)
        ├─ [bonus] light_reaches()  (ışık başına: ışığa bakıyor mu? öyleyse any-hit gölge ışını)
        │      └─ is_in_shadow()    (mandatory: en yakın çarpma; bonus: herhangi bir çarpma, §19)
        ├─ calc_diffuse()        (noktaya ulaşan her ışık için)
        ├─ [bonus] calc_specular() (noktaya ulaşan her ışık için)
        └─ clamp_color()         (son [0,255] sınırlaması)
```

Bonus kare (yukarıdaki akışı çağıran kısım):
```
mlx_loop_hook → loop_hook_bonus()
   → dt, fare bakışı, yürüme, seçili obje/ışığı taşıma              (§20.3, §21, §22)
   → dirty ise: pick_step() → render_threads()                       (§20.4, §20.2)
        └─ n thread, thread i i, i+n, ... blok satırlarını çizer     her blok = bir ışın (§20.1)
   → mlx_put_image_to_window() → draw_overlay()   (fps, mod, thread'ler, seçim, tuş yardımı)
```

## Proje Yapısı Notları

- `math3d`, bağımsız bir statik kütüphaneye (`libmath3d.a`, `math/Makefile` ile derlenir) ayrıldı; önceki bir projeden (fdf) alındı ve `libft` gibi bağlanıyor.
- `t_ray`, `t_hit`, `t_camera_vectors`, `t_viewport`, `t_quadratic`, `t_cap_hit`, `t_intersect_func`, `t_bool`/`TRUE`/`FALSE` hepsi `engine/engine.h`'de durur; parser'ı yalnızca motoru ilgilendiren iç yapılara bağlamamak için ortak `types.h`'den uzak tutuldu. Yalnızca bonusa özel motor tipleri (`t_quadric`, `t_quadratic_coefs`) `engine/engine_bonus.h`'de aynı kuralı izler.
- `WIDTH`/`HEIGHT`/`EPSILON` `engine/engine_settings.h`'de durur, bonus kodun mandatory dosyaları değiştirmeden üzerine yazabilmesi için `#ifndef` ile korunur. Her bonus ayarı (`SHININESS`, `SPECULAR_STRENGTH`, `CHECKER_SIZE`, `BUMP_FREQUENCY`, `MOVE_SPEED`, `OBJECT_SPEED`, `MOUSE_SENSITIVITY`, `MAX_PITCH`, thread ve kalite ayarları, overlay yazı tipi ve rengi) `engine/engine_settings_bonus.h`'de yaşar.
- **Bonus kodun katmanları** (bağımlılık yalnızca aşağı doğrudur): `events/` (tuşlar, döngü kancası, fare, şeyleri taşıma) ve `render/` (bloklar, thread'ler, overlay, seçim yazısı) `engine/`'i kullanır; `engine/` pencereleri ya da tuşları bilmez. Bu yüzden `object_bonus.c` (yalnızca bir `t_scene` üzerinde çalışır) `engine/`'dedir, `object_move_bonus.c` (`t_view` okur) ise `events/`'te.
- `t_view` (`render_bonus.h`), döngünün iki kare arasında ihtiyaç duyduğu her şeyi tutar: basılı tuş bitleri, `dirty`, overlay ve kalite ayarları, thread sayısı, seçim, kare zamanlaması.
- Bellek: bonus döngünün tek ayırmaları overlay yazılarıdır; her karede açılıp kapanan bir çöp toplayıcı scope'undan, ana thread'de alınırlar.