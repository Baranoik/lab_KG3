# Карта проекта lab_KG3

Исходники .cpp и заголовки .h лежат в `src/`, модели OBJ — в `models/`, объектные файлы компилятор создаёт в `build/`.

**Начни с [main.cpp](src/main.cpp).** Внизу файла находится точка входа `main()`. Выше — функция `render()`, которая управляет отрисовкой. Чтобы понять порядок действий, читай вызовы в этом файле. В каждом модуле файл .h содержит объявления, а .cpp — реализацию.

## 1. Что делается один раз

```mermaid
flowchart TD
    M["main()"] --> O["obj.cpp · load_obj()"]
    V["models/vase.obj или путь из argv[1]"] --> O
    M --> T["texture.cpp · make_texture()"]
    O -->|Mesh| R["main.cpp · render()"]
    T -->|Image texture| R
    A["Угол в радианах из argv[2] или 0"] --> R
    R -->|Image frame| B["output.cpp · save_bmp()"]
    B --> F["frame.bmp"]
    F -->|make window| W["Окно SFML 2"]
```

**Два разных Image.** Из texture читаем цвет узора. В frame записываем освещённую сцену. Вызов make run создаёт BMP. В режиме make window библиотека SFML показывает уже готовый файл.

## 2. Как render() обрабатывает треугольник

Перед циклом создаются буфер цвета frame и буфер глубины depth на 960 × 720 позиций. Глубина сначала везде равна 1. Матрицы вычисляются один раз за кадр.

```mermaid
flowchart TD
    M["vertex_shader.cpp · model_matrix()"] -->|Model| V["vertex_shader()"]
    C["camera.cpp · Camera"] -->|View и Projection| V
    T["Очередной Triangle из mesh"] --> V
    V -->|clip| CL["clipping.cpp · clip_triangle()"]
    CL -->|Нет видимой части| NEXT["Следующий треугольник"]
    CL -->|Для каждой оставшейся части| D["viewport.cpp · perspective_divide()"]
    D -->|ndc| VP["viewport.cpp · viewport()"]
    VP -->|screen| BB["rasterizer.cpp · bounding_box()"]
    BB -->|Bounds| XY["Циклы по y и x внутри прямоугольника"]
```

**Почему два цикла по треугольникам?** После отсечения одного угла у треугольника остаётся четырёхугольник. Его разбиваем на два треугольника. Внешний цикл берёт исходную грань, внутренний обходит получившиеся части.

## 3. Как решается судьба одного пикселя

```mermaid
flowchart TD
    P["Центр пикселя (x + 0.5, y + 0.5)"] --> B{"rasterizer.cpp · barycentric()"}
    B -->|Снаружи| N["continue · следующий пиксель"]
    B -->|Внутри| Z{"z_buffer.cpp · depth_test()"}
    Z -->|Дальше или на той же глубине| N
    Z -->|Ближе| I["interpolation.cpp · interpolate()"]
    I -->|point.uv| T["texture.cpp · sample_texture()"]
    I -->|point.normal и point.world| S["pixel_shader.cpp · pixel_shader()"]
    T -->|Цвет узора| S
    E["camera.eye"] --> S
    S --> F["frame.at(x,y) · запись RGB"]
    F --> N
```

Веса weights выходят из barycentric через ссылку. Их читают две функции. depth_test использует экранные веса для глубины и при успехе меняет depth[y*width+x]. interpolate учитывает w при вычислении UV, нормали и мировой позиции. Если проверка глубины провалена, код пропускает выборку текстуры и освещение.

## 4. Словарь данных из [types.h](src/types.h)

| Тип | Что хранит | Пример в коде |
|---|---|---|
| Vec | Три числа. Смысл зависит от переменной | weights — три веса, color — RGB, uv использует x и y |
| Matrix | Таблицу 4 × 4 | model, view, projection |
| Vertex | Позицию, нормаль, UV, w и мировую позицию | point после интерполяции хранит данные фрагмента |
| Triangle | Массив из трёх Vertex | clip, ndc, screen — стадии одного треугольника |
| Mesh | Вектор треугольников | Вся модель или результат отсечения |
| Bounds | Границы прямоугольника | left, right, top, bottom |
| Image | Ширину, высоту и массив цветов | texture, frame |

## 5. Куда идти с вопросом

| Вопрос | Открыть |
|---|---|
| Как 5/3/8 превращается в вершину? | [obj.cpp](src/obj.cpp) и [models/vase.obj](models/vase.obj) |
| Где камера, как поворачивается модель? | [camera.cpp](src/camera.cpp), [vertex_shader.cpp](src/vertex_shader.cpp) |
| Где геометрия обрезается и попадает на экран? | [clipping.cpp](src/clipping.cpp), [viewport.cpp](src/viewport.cpp) |
| Откуда берутся веса и кто выигрывает по глубине? | [rasterizer.cpp](src/rasterizer.cpp), [z_buffer.cpp](src/z_buffer.cpp) |
| Как на вазу попадают ромбы и блик? | [interpolation.cpp](src/interpolation.cpp), [texture.cpp](src/texture.cpp), [pixel_shader.cpp](src/pixel_shader.cpp) |
| Где записывается файл? | [output.cpp](src/output.cpp) |
| Как проверить вычисления на простом треугольнике? | [tests.cpp](src/tests.cpp) и команда make test |
| Как всё собрать? | [Makefile](Makefile), [README.md](README.md) |
