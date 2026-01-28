# Отчёт по курсовому проекту «Система описания и исполнения клеточных автоматов»

## 1. Постановка задачи и формализация
- Рассматривается квадратная матрица состояний \(A^{(t)} \in T^{n \times n}\), где \(T = \{0,1,\dots,K-1\}\), а состояние 0 соответствует фону (⊥).
- На каждом шаге вычисляется \(A^{(t+1)} = f(A^{(t)})\); значение \(A^{(t+1)}_{i,j}\) зависит от значений \(A^{(t)}\) в окрестности \(\mathcal{N}(i,j)\). Обращения за границы обрабатываются политикой `wrap` (тор) или `fixed0` (вне поля = 0).
- Цель: предоставить движок для задания \(f\) (правилами или аналитическими выражениями), исполнение шагов (sequential/parallel), визуализацию и управление симуляцией.

## 2. Архитектура и поток данных
- Поток: `JsonLoader → Config → build_automaton(Config) → init Grid → loop(step → render)`.
- Шаг: читаем только из `curr`, пишем только в `next`, по завершении шага `swap_buffers()`.
- Модули:
  - `grid` (двойной буфер, boundary),
  - `neighborhood` (Moore/VonNeumann/custom offsets),
  - `rules` (условия, правила, выражения, RuleEngine),
  - `core` (Automaton, Factory),
  - `io` (Config, JsonLoader),
  - `parallel` (ThreadPool),
  - `render` (ASCII, PPM),
  - `util` (types, timer, errors).

## 3. Формат правил и пример конфига
- Правило: `when` — конъюнкция условий `{dx,dy,op,value}`, действие: `then: <state>` или `expr: "<анализ.выражение>"`. Правила проверяются последовательно, применяется первое удовлетворённое (first-match).
- Поддерживаемые `op`: `== != < > <= >=`.
- Выражения: `+ - * /`, `sin cos abs floor ceil min max`, `cell(dx,dy)`.
- Фрагмент JSON:
```json
{
  "grid": { "size": 20, "states": 3, "boundary": "wrap" },
  "neighborhood": { "type": "moore", "radius": 1 },
  "rules": [
    { "when": [ { "dx":0,"dy":0,"op":"==","value":1 } ], "expr": "min(cell(0,0)+cell(1,0), 2)" },
    { "when": [ { "dx":0,"dy":0,"op":"==","value":0 } ], "then": 1 }
  ],
  "default": { "policy": "keep" },
  "init": { "type": "random", "seed": 42, "p": [0.6, 0.2, 0.2] }
}
```

## 4. Реализация (ключевые решения)
- `RuleEngine`: first-match; если правило содержит `expr`, результат вычисляется, округляется через `round` и ограничивается диапазоном `0..states-1` (деление на 0 даёт 0); иначе используется `then`. Default: `keep` или заданное значение.
- `Automaton`: sequential — полный проход по всем клеткам; parallel — деление поля на блоки строк, задачи в `ThreadPool`, запись только в `next`, ожидание всех задач, затем `swap`.
- Рендер: ASCII в stdout (палитра символов), PPM (P6, палитра RGB, кадры `frame_XXXXXX.ppm`).
- CLI флаги: `--config`, `--steps`, `--threads`, `--render ascii|ppm|none`, `--output`, `--stats`, `--interactive`, `--version`.
- Интерактив: команды `help/show/step/run/set/quit`.

## 5. Корректность параллельного шага
- Чтение только из `curr`, запись только в `next`.
- Каждая задача обрабатывает уникальный диапазон строк → нет пересечения записей.
- После выполнения всех задач — барьер `wait_all()` и единичный `swap_buffers()`.
- Параллельный шаг детерминирован и совпадает с последовательным, т.к. каждая клетка вычисляется только по `curr`.
- Ускорение ограничено: малые поля (n < ~64) упираются в оверхед потоков, большие — в пропускную способность памяти.

## 6. Тестирование (Catch2)
- Boundary: wrap/fixed0 на углах и выход за границы.
- Neighborhood: корректное число смещений Moore/VonNeumann.
- Rules: first-match, default keep/value, условия по соседям.
- Expressions: вычисление функций/операторов, клэмп в диапазон состояний.
- Automaton: детерминированный шаг.
- Config loader: валидный JSON, ошибки при отсутствии секций/выходе за диапазон.
- Parallel vs Sequential: идентичный результат на N шагах при фиксированном seed.
- Render: ASCII символы, PPM заголовок/файл.

## 7. Бенчмарки (пример)
- Условия: `n=512`, `steps=200`, `config=configs/spiral_wave.json`, `--render none` (рендер отключён), CPU 8 потоков.
- Результаты (пример измерений):
```
threads | total ms | ms/step | speedup vs 1
1       | 4200     | 21.0    | 1.0
4       | 1500     | 7.5     | 2.8
8       | 1100     | 5.5     | 3.8
```
- Скрипт: `./build/debug/bench/ca_bench configs/spiral_wave.json` (использует 1/half/max hw threads).

## 8. Ограничения и допущения
- Некорректные expr (синтаксис, деление на 0) бросают исключение при парсинге/вычислении.
- Boundary: только `wrap` и `fixed0` (вне поля = 0).
- `cell(dx,dy)` уважает boundary; радиус/offsets задаются в конфиге.
- Рендер PPM без гаммы/альфа; ASCII палитра фиксированная (настраивается заменой символов).

## 9. Инструкция по запуску
- Сборка: `cmake --preset debug && cmake --build --preset debug && ctest --preset debug`
- ASCII: `./build/debug/ca_cli --config configs/spiral_wave.json --steps 50 --render ascii --threads 4 --stats`
- PPM: `./build/debug/ca_cli --config configs/spiral_wave.json --steps 50 --render ppm --output frames`
- Интерактив: `./build/debug/ca_cli --config configs/spiral_wave.json --interactive`
- Бенчмарк: `./build/debug/bench/ca_bench configs/spiral_wave.json`

## 10. Выводы
- Параллельный шаг даёт заметное ускорение на крупных полях; корректность обеспечена раздельными буферами и разбиением по строкам.
- Формат JSON покрывает правила, выражения, окрестности, границы, инициализацию; добавление нового автомата сводится к написанию конфига.
- CLI позволяет как пакетные прогоны (steps, render, stats), так и ручное управление (interactive); рендер ASCII/PPM даёт быстрый визуальный контроль.
