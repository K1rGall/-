# Формат конфигурации JSON

Минимальные разделы:
- `grid`: `{ "size": <int>, "states": <int>, "boundary": "wrap"|"fixed0" }`
- `neighborhood`: `{ "type": "moore"|"vonneumann"|"custom", "radius": <int>, "offsets": [{ "dx": <int>, "dy": <int> }] }`
- `rules`: массив правил, каждое правило: `{ "when": [condition...], "then": <state> }` или `{ "when": [...], "expr": "<expression>" }`
  - `condition`: `{ "dx": <int>, "dy": <int>, "op": "==|!=|<|>|<=|>=", "value": <state> }`
- `default`: `{ "policy": "keep"|"value", "value": <state> }`
- `init` (опционально): `{ "type": "random"|"cells"|"none", ... }`

### Выражения (`expr`)
- Поддержаны операторы `+ - * /` и функции `sin, cos, abs, floor, ceil, min, max`.
- Доступ к соседям: `cell(dx,dy)` (использует политику границ).
- Результат округляется до ближайшего целого и ограничивается диапазоном `0..states-1`.

### Boundary
- `wrap` — тор (координаты за пределами поля заворачиваются).
- `fixed0` — за пределами всегда состояние 0.

### Neighborhood
- `type: "moore"` + `radius` — квадратная окрестность без центра.
- `type: "vonneumann"` + `radius` — крестовая окрестность.
- `type: "custom"` + `offsets` — произвольный список смещений `{dx,dy}`.

### Default policy
- `keep` — если ни одно правило не совпало, ячейка сохраняет текущее состояние.
- `value` — если нет совпадений, установить `default.value`.

### Init
- `random`: `{ "type": "random", "seed": <int>, "p": [probabilities...] }`
  - `p` длиной `states`; если пустой, используются равные веса.
- `cells`: `{ "type": "cells", "cells": [ {"x":<int>,"y":<int>,"v":<state>} ] }`
- `none`: заполнение нулями.

### Полный пример
```json
{
  "grid": { "size": 32, "states": 3, "boundary": "wrap" },
  "neighborhood": { "type": "moore", "radius": 1 },
  "rules": [
    {
      "when": [
        { "dx": 0, "dy": 0, "op": "==", "value": 1 },
        { "dx": 1, "dy": 0, "op": "==", "value": 1 }
      ],
      "then": 2
    },
    { "when": [ { "dx": 0, "dy": 0, "op": "==", "value": 0 } ], "then": 1 }
  ],
  "default": { "policy": "keep" },
  "init": { "type": "random", "seed": 42, "p": [0.6, 0.2, 0.2] }
}
```
