# Архитектура CA Engine

## Модули библиотеки `ca_lib`
- `grid` — хранение состояния (`Grid` с двойным буфером), политики границ (`Boundary`).
- `neighborhood` — генераторы окрестностей (Moore/VonNeumann/custom).
- `rules` — модель условий/правил и `RuleEngine` (first-match + default policy).
- `core` — `Automaton` (шаг симуляции sequential/parallel), `Factory` сборка из `Config`.
- `io` — структуры `Config` и `JsonLoader` с валидацией.
- `parallel` — простой `ThreadPool` для параллельного шага.
- `render` — `AsciiRenderer` и `PpmRenderer`.
- `util` — базовые типы, ошибки, таймер.

## Поток данных
1. CLI читает JSON-конфиг (`JsonLoader`) → `Config`.
2. `build_automaton(Config)` создаёт `Grid`, `Neighborhood`, `RuleEngine`, применяет инициализацию.
3. В цикле шагов `Automaton::step_sequential()` или `step_parallel(t)`:
   - читает `curr`, пишет в `next`, затем свап буферов.
4. Рендер: ASCII в stdout или PPM в файлы.

## Параллельный шаг
- Деление по блокам строк; каждая задача обрабатывает диапазон `y`.
- `ThreadPool` выполняет задачи; после завершения всех задач выполняется `swap_buffers`.

## Расширения
- Добавить новые политики границ (clamp), новые рендеры (SDL/SFML), больше примеров конфигов, CI.
