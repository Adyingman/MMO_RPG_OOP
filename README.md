# MMO RPG — Работа №1: Игровое поле и юниты (C++17)

Репозиторий: https://github.com/Adyingman/MMO_RPG_OOP.git

## Архитектура проекта
* `Attributes.hpp / .cpp` — классы атрибутов (`Health`, `Armor`, `Attack`) с инкапсуляцией и проверкой инвариантов.
* `Unit.hpp / .cpp` — абстрактный класс `Unit`, 3 категории (`Infantry`, `Archer`, `Cavalry`) и 6 конкретных видов (`Swordsman`, `Spearman`, `LightArcher`, `HeavyArcher`, `Cataphract`, `HorseArcher`).
* `UnitFactory.hpp / .cpp` — порождающий паттерн **Factory Method** (`UnitFactory` и конкретные фабрики по категориям).
* `GameField.hpp / .cpp` — игровое поле с единым источником истины, глубоким копированием (Правило пяти) и собственным итератором по занятым клеткам.
* `main.cpp` — демонстрация трёх обязательных сценариев.

## Контракт API и принятые решения
1. **Обработка ошибок:** При нарушении границ поля, попытке занять занятую клетку или превышении лимита `maxUnits` выбрасываются стандартные исключения (`std::invalid_argument`, `std::out_of_range`, `std::runtime_error`) строго **до** изменения состояния поля.
2. **Расчёт урона:** В методе `Unit::takeDamage(rawDamage)` броня уменьшает входящий урон ровно один раз (`std::max(0, rawDamage - armor)`), после чего итоговый урон вычитается из текущего здоровья (не ниже `0`).
3. **Модель «логический ID + снимок поля»:** При создании нового юнита генерируется уникальный `id`. При глубоком копировании (`clone()`) копия `GameField` представляет собой независимый снимок (snapshot) состояния мира: юниты в копии сохраняют логические `id` оригинала, но расположены в отдельных областях памяти, поэтому изменение или удаление по `id` в копии никак не затрагивает оригинал.
4. **Контракт итератора и безопасное удаление:** Итератор `GameField::Iterator` обходит только занятые клетки и поддерживает независимые одновременные проходы (вложенные циклы). Любые операции, изменяющие структуру контейнера (`addUnit`, `spawnUnit`, `removeUnit`, `removeUnitById`, `clear`), инвалидируют активные итераторы. Поэтому для удаления юнитов во время обхода применяется двухпроходный подход: сначала ID собираются в `std::vector<int>`, а затем удаление выполняется после завершения цикла.
5. **Постусловие перемещения (`Move semantics`):** После перемещения (`GameField(GameField&&)` или `operator=(GameField&&)`) исходное поле остаётся в валидном, но пустом состоянии (`size() == 0`, `empty() == true`), и с ним можно безопасно продолжать работу (добавлять новых юнитов).
6. **Обоснование собственного класса итератора:** Классы `GameField::Iterator` и `GameField::ConstIterator` инкапсулируют внутренний контейнер `std::vector<std::unique_ptr<Unit>>` и при разыменовании (`operator*`) возвращают сразу ссылку на объект `Unit&` вместо умного указателя. Это скрывает детали хранения от клиентского кода (позволяя в будущем заменить вектор на разреженную сетку без изменения циклов в `main.cpp`).



## Обоснование паттерна (Factory Method)
Выбран паттерн **Factory Method**: абстрактный класс `UnitFactory` определяет единый интерфейс `createUnit`, а конкретные фабрики (`InfantryFactory`, `ArcherFactory`, `CavalryFactory`) инкапсулируют создание конкретных классов своей категории. Это изолирует `GameField` и клиентский код от прямых зависимостей и позволяет добавлять новые категории войск без изменения существующего кода (принцип Open/Closed).

## Сборка из командной строки
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Attributes.cpp Unit.cpp UnitFactory.cpp GameField.cpp main.cpp -o mmo_rpg
./mmo_rpg
```

# MMO RPG — Работа №2: База, окружение и взаимодействия (C++17)

Репозиторий: https://github.com

## Архитектура проекта
* `Attributes.hpp / .cpp` — классы атрибутов (`Health`, `Armor`, `Attack`) с инкапсуляцией и проверкой инвариантов.
* `Unit.hpp / .cpp` — абстрактный класс `Unit` (наследует `IObservable`), 3 категории (`Infantry`, `Archer`, `Cavalry`), 6 видов юнитов и боевое взаимодействие (`attackTarget`).
* `UnitFactory.hpp / .cpp` — порождающий паттерн **Factory Method** (`UnitFactory` и конкретные фабрики по категориям).
* `GameField.hpp / .cpp` — игровое поле с единым источником истины, глубоким копированием и собственным итератором по занятым клеткам.
* `Observer.hpp` — интерфейсы `IObserver` / `IObservable` и структура события `UnitEvent` для уведомления базы о ранении и гибели юнитов.
* `Base.hpp / .cpp` — класс базы (`Base : public IObserver`), создающий юнитов через фабрики и контролирующий лимит живых юнитов по событиям.
* `Terrain.hpp / .cpp` — классы ландшафта (`Plain`, `Forest`, `Swamp`), матрица карты `TerrainMap` и паттерн **Proxy** (`TerrainProxy`).
* `NeutralObject.hpp / .cpp` — нейтральные объекты (`TreasureChest`, `Trap`, `Altar`, `EnergySource`), паттерн **Strategy** (`IInteractionStrategy`) и перегруженные операторы (`+=`, `-=`, `==`).
* `main.cpp` — демонстрация всех сценариев Работы №2 и регрессионная проверка Работы №1.

## Контракт API и принятые решения
1. **Модель юнитов:** Сохранена иерархия из Работы №1 (6 конкретных классов в 3 категориях). Необязательное выделение неизменяемых метаданных (`UnitTypeInfo`/Flyweight) не используется, так как все характеристики инкапсулированы в классах-атрибутах.
2. **Наблюдатель и подписки (`Observer`):** База хранит только логические ID своих живых юнитов (наблюдение без дублирования объектов). При глубоком копировании (`clone()`) список подписчиков `IObservable` не копируется, поэтому действия над клонами юнитов не влияют на оригинальную базу. При гибели юнита лимит базы освобождается строго один раз.
3. **Ландшафт, `TerrainProxy` и порядок проверок при перемещении:** Порядок проверок при вызове `moveUnitWithTerrain`: **границы карты -> занятость целевой клетки -> проходимость через `TerrainProxy`**. При отказе на любом шаге выбрасывается исключение, а координаты юнита не меняются. Проходимость задаётся отдельным методом `bool isPassable(const Unit&)`, нейтральный множитель скорости (`Plain`) равен `1.0`, а конница (`Cavalry`) не может входить в лес (`Forest`). Бонусы защиты и скорости рассчитываются чисто от базовых параметров и текущей клетки без накопления при повторных запросах.
4. **Нейтральные объекты, `Strategy` и политика повторного взаимодействия:** Реализованы именованные операции (`collect`, `trigger`, `empower`) и перегруженные операторы (`unit += obj` для усиления/лечения, `unit -= obj` для ловушек, `==` для сравнения объектов по типу и позиции). Объект `Altar` динамически меняет стратегию в зависимости от категории юнита. Политика повторного срабатывания и длительности:
   * `TreasureChest` — **одноразовый** (после первого сбора `isCollected() == true`, повторный вызов `collect` награду не начисляет).
   * `Trap` — **многоразовая** (каждое срабатывание через `trigger` или `-=` повторно наносит фиксированный урон).
   * `EnergySource` и `Altar` — **многоразовые** с мгновенным постоянным эффектом восстановления здоровья (в пределах `maxHealth`, без накапливаемых временных баффов).

## Сборка из командной строки
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Attributes.cpp Unit.cpp UnitFactory.cpp GameField.cpp Terrain.cpp NeutralObject.cpp Base.cpp main.cpp -o mmo_rpg
./mmo_rpg
```

# MMO RPG — Работа №3: Интерактивное управление игрой (C++17)

Репозиторий: https://github.com

## Архитектура и преемственность модулей (Работы №1–3)
* `Attributes.hpp / .cpp` (Лаба 1) — классы атрибутов (`Health`, `Armor`, `Attack`) с инкапсуляцией и проверкой инвариантов.
* `Unit.hpp / .cpp` (Лаба 1–2) — абстрактный `Unit` (`IObservable`), 3 категории, 6 видов юнитов, боевое взаимодействие (`attackTarget`) и лечение (`heal`).
* `UnitFactory.hpp / .cpp` (Лаба 1) — порождающий паттерн **Factory Method**.
* `GameField.hpp / .cpp` (Лаба 1) — игровое поле с единым источником истины, глубоким копированием и собственным итератором.
* `Observer.hpp` (Лаба 2) — паттерн **Observer** для уведомления базы о событиях юнитов.
* `Terrain.hpp / .cpp` (Лаба 2) — ландшафт (`Plain`, `Forest`, `Swamp`), `TerrainMap` и паттерн **Proxy** (`TerrainProxy`).
* `NeutralObject.hpp / .cpp` (Лаба 2) — нейтральные объекты (`TreasureChest`, `Trap`, `Altar`, `EnergySource`), паттерн **Strategy** и перегруженные операторы.
* `Building.hpp / .cpp` и `Base.hpp / .cpp` (Лаба 2–3) — база (`IObserver`), минимальная модель зданий (`Building`), единый учёт ресурсов и исследований.
* `GameMediator.hpp / .cpp` (Лаба 3) — паттерн **Mediator** для координации всех подсистем без циклов владения.
* `GameFacade.hpp / .cpp` (Лаба 3) — паттерн **Facade**, единая точка входа для всех операций и текстового ввода.
* `Command.hpp / .cpp` (Лаба 3) — паттерн **Command** (`ICommand` и 11 конкретных классов команд).
* `Handler.hpp / .cpp` (Лаба 3) — паттерн **Chain of Responsibility** для разбора и валидации консольных команд.
* `main.cpp` — автоматическая демонстрация сценариев №1–4, регрессия Лаб 1–2 и интерактивный цикл ввода.

## Таблица адаптаций и согласованного владения

| Компонент | Роль и изменения в Работе №3 | Владение и время жизни |
| :--- | :--- | :--- |
| `GameField` | Сохранена модель из Лабы 1 без изменений API | Единолично владеет юнитами через `std::vector<std::unique_ptr<Unit>>` |
| `Base` | Добавлены здания (`std::vector<Building>`) и исследования (`std::set<std::string>`) | Хранит только логические ID живых юнитов (наблюдение через `IObserver`) |
| `GameMediator` | Координирует `GameField`, `TerrainMap`, `Base` и `UnitFactory` | Хранит невладеющие ссылки (`&`), не дублирует данные |
| `GameFacade` | Единый прикладной интерфейс и точка запуска `processInput` | Владеет экземпляром `GameMediator` по значению и головой цепочки `std::unique_ptr<Handler>` |
| `Handler` / `ICommand` | Разбор строк и инкапсуляция параметров действий пользователя | Каждый узел цепочки владеет следующим через `std::unique_ptr<Handler>` (`next_`) |

## Сборка и запуск из командной строки
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Attributes.cpp Unit.cpp UnitFactory.cpp GameField.cpp Terrain.cpp NeutralObject.cpp Building.cpp Base.cpp GameMediator.cpp GameFacade.cpp Command.cpp Handler.cpp main.cpp -o mmo_rpg
./mmo_rpg
```

# MMO RPG — Работа №4: Гибкая система логирования (C++17)

Репозиторий: https://github.com

## Архитектура и преемственность модулей (Работы №1–4)
* `Attributes.hpp / .cpp` (Лаба 1) — классы атрибутов (`Health`, `Armor`, `Attack`) с инкапсуляцией и проверкой инвариантов.
* `Unit.hpp / .cpp` (Лаба 1–4) — абстрактный `Unit` (`IObservable`), 3 категории, 6 видов юнитов, боевое взаимодействие (`attackTarget`), лечение (`heal`) и потоковый вывод (`operator<<`).
* `UnitFactory.hpp / .cpp` (Лаба 1) — порождающий паттерн **Factory Method**.
* `GameField.hpp / .cpp` (Лаба 1) — игровое поле с единым источником истины, глубоким копированием и собственным итератором.
* `Observer.hpp` (Лаба 2) — паттерн **Observer** для уведомления базы о событиях юнитов.
* `Terrain.hpp / .cpp` (Лаба 2) — ландшафт (`Plain`, `Forest`, `Swamp`), `TerrainMap` и паттерн **Proxy** (`TerrainProxy`).
* `NeutralObject.hpp / .cpp` (Лаба 2–4) — нейтральные объекты (`TreasureChest`, `Trap`, `Altar`, `EnergySource`), паттерн **Strategy**, перегруженные операторы и `operator<<`.
* `Building.hpp / .cpp` и `Base.hpp / .cpp` (Лаба 2–4) — база (`IObserver`), модель зданий (`Building`), единый учёт ресурсов, исследований и `operator<<`.
* `GameMediator.hpp / .cpp` (Лаба 3–4) — паттерн **Mediator**, координирующий все подсистемы и записывающий события через `LoggingProxy`.
* `GameFacade.hpp / .cpp` (Лаба 3–4) — паттерн **Facade**, единая точка входа для всех операций и пользовательского ввода (`USER`).
* `Command.hpp / .cpp` и `Handler.hpp / .cpp` (Лаба 3–4) — паттерны **Command** и **Chain of Responsibility**, включая команды `set_logger`, `set_format`, `damage` и `gather`.
* `LogEvent.hpp / .cpp` (Лаба 4) — структура события логирования (`timestamp`, `level`, `source`, `message`) с генерацией времени в формате ISO.
* `LogFormatter.hpp / .cpp` (Лаба 4) — паттерн **Adapter** (`ILogFormatter`, `TextFormatter`, `JsonFormatter` с экранированием спецсимволов, `CsvFormatter` с заменой `;` и переносов строк, фабрика `createFormatter`).
* `Logger.hpp / .cpp` (Лаба 4) — интерфейс `ILogger` и реализации `ConsoleLogger`, `FileLogger` (RAII, запрет копирования), `NullLogger`.
* `LoggingProxy.hpp / .cpp` (Лаба 4) — паттерн **Proxy** для динамического переключения приёмников вывода и форматов в рантайме.
* `main.cpp` — автоматическая демонстрация сценариев №1–4 Лабы 4, проверка `operator<<` и интерактивный консольный цикл.

## Контракт подсистемы логирования и управление ресурсами
1. **Управление файловым ресурсом (RAII и семантика копирования):** Класс `FileLogger` владеет объектом `std::ofstream`. Копирующий конструктор и копирующее присваивание явно запрещены (`= delete`), чтобы исключить совместное владение открытым файловым дескриптором. Закрытие файла выполняется автоматически в деструкторе `~FileLogger()`, в том числе при переключении логгера в `LoggingProxy::setLogger` через `std::unique_ptr<ILogger>`. LoggingProxy является единоличным владельцем активного приёмника (std::unique_ptr<ILogger>), тогда как игровые подсистемы (GameFacade, GameMediator) разделяют ссылку только на сам прокси (std::shared_ptr<LoggingProxy>), что гарантирует отсутствие висячих указателей при смене логгера и единичное форматирование события внутри LoggingProxy::log.
2. **Адаптеры форматов (`ILogFormatter`):** Поддерживаются форматы `text` (`[timestamp] [level] [source] message`), `json` (с экранированием `"`, `\`, `\n`, `\r`, `\t`) и `csv` (с заменой `;` и переводов строк на пробелы).
3. **Категории событий:** Логируются действия пользователя (`USER`), события юнитов (`UNIT:<Type>`), действия базы (`BASE`), расчёт урона и уничтожение юнитов (`COMBAT` с уровнем `ALERT` при гибели) и взаимодействия с окружением (`ENV`).
4. **Потоковый вывод (`operator<<`):** Для классов `Unit`, `Base` и `NeutralObject` определена перегрузка `std::ostream& operator<<(std::ostream&, const T&)` для унифицированной сериализации состояния в поток и логгер.

## Сборка и запуск из командной строки
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Attributes.cpp Unit.cpp UnitFactory.cpp GameField.cpp Terrain.cpp NeutralObject.cpp Building.cpp Base.cpp LogEvent.cpp LogFormatter.cpp Logger.cpp LoggingProxy.cpp GameMediator.cpp GameFacade.cpp Command.cpp Handler.cpp main.cpp -o mmo_rpg
./mmo_rpg
```

# MMO RPG — Работа №5: Сериализация состояния программы (C++17)

Репозиторий: https://github.com

## Архитектура и преемственность модулей (Работы №1–5)
* `Attributes.hpp / .cpp` (Лаба 1) — классы атрибутов (`Health`, `Armor`, `Attack`) с инкапсуляцией и проверкой инвариантов.
* `Unit.hpp / .cpp` (Лаба 1–5) — абстрактный `Unit` (`IObservable`), 3 категории, 6 видов юнитов, боевое взаимодействие, `operator<<` и восстановление состояния (`restoreState`).
* `UnitFactory.hpp / .cpp` (Лаба 1) — порождающий паттерн **Factory Method**.
* `GameField.hpp / .cpp` (Лаба 1–5) — игровое поле с единым источником истины, глубоким копированием и собственным итератором.
* `Observer.hpp` (Лаба 2) — паттерн **Observer** для уведомления базы о событиях юнитов.
* `Terrain.hpp / .cpp` (Лаба 2) — ландшафт (`Plain`, `Forest`, `Swamp`), `TerrainMap` и паттерн **Proxy** (`TerrainProxy`).
* `NeutralObject.hpp / .cpp` (Лаба 2–5) — нейтральные объекты (`TreasureChest`, `Trap`, `Altar`, `EnergySource`), паттерн **Strategy**, перегруженные операторы и `operator<<`.
* `Building.hpp / .cpp` и `Base.hpp / .cpp` (Лаба 2–5) — база (`IObserver`), модель зданий (`Building`), единый учёт ресурсов, исследований и восстановление состояния.
* `GameMediator.hpp / .cpp` и `GameFacade.hpp / .cpp` (Лаба 3–5) — паттерны **Mediator** и **Facade**, единая точка входа для всех операций, включая `saveGame` и `loadGame`.
* `Command.hpp / .cpp` и `Handler.hpp / .cpp` (Лаба 3–5) — паттерны **Command** и **Chain of Responsibility**, включая команды `save <filename>` и `load <filename>`.
* `LogEvent.hpp / .cpp`, `LogFormatter.hpp / .cpp`, `Logger.hpp / .cpp`, `LoggingProxy.hpp / .cpp` (Лаба 4) — подсистема логирования (RAII, `Adapter`, `Proxy`, `USER`, `UNIT`, `BASE`, `COMBAT`, `ENV`, `SAVE`, `LOAD`).
* `GameMemento.hpp / .cpp` (Лаба 5) — DTO-структуры 5 категорий состояния (`UnitData`, `BaseData`, `MapData`, `NeutralObjectData`, `GameProgressData`), снимок `GameMemento` и детерминированный расчёт контрольной суммы **CRC32**.
* `GameEngine.hpp / .cpp` (Лаба 5) — класс `Originator` с методами `createMemento()` и атомарным восстановлением `restore(const GameMemento&)`.
* `FileValidator.hpp / .cpp` (Лаба 5) — предварительная проверка сигнатуры `GAME_SAVE_V1`, версии формата и контрольной суммы `CRC32` до изменения игрового состояния.
* `GamePersistence.hpp / .cpp` (Лаба 5) — классы `GameSaver` и `GameLoader` с RAII (`std::ofstream`/`std::ifstream`) и ручной JSON-сериализацией.
* `main.cpp` — автоматическая демонстрация сценариев №1–4 Лабы 5 и интерактивный консольный цикл.

## Формат файла сохранения и гарантии атомарности
1. **Структура файла:**
   * Строка 1: сигнатура `GAME_SAVE_V1`
   * Строка 2: версия формата `VERSION 1`
   * Строка 3: контрольная сумма `CRC32 <uint32>` (алгоритм IEEE 802.3 / ISO 3309 по байтам JSON-тела в кодировке UTF-8)
   * Строки 4..N: сериализованный JSON-объект со всеми 5 категориями состояния.
2. **Атомарность загрузки и RAII:** Все файловые потоки управляются через локальные объекты `std::ifstream` / `std::ofstream` (гарантированное закрытие при выходе из области видимости или исключении). Перед заменой рабочего состояния `GameLoader` полностью проверяет сигнатуру, версию, CRC32 и синтаксис JSON, а `GameEngine::restore` подготавливает все объекты во временных структурах; при любой ошибке выбрасывается `std::runtime_error`, а текущее состояние игры остаётся нетронутым.

## Сборка и запуск из командной строки
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Attributes.cpp Unit.cpp UnitFactory.cpp GameField.cpp Terrain.cpp NeutralObject.cpp Building.cpp Base.cpp LogEvent.cpp LogFormatter.cpp Logger.cpp LoggingProxy.cpp GameMemento.cpp GameEngine.cpp FileValidator.cpp GamePersistence.cpp GameMediator.cpp GameFacade.cpp Command.cpp Handler.cpp main.cpp -o mmo_rpg
./mmo_rpg
```

# MMO RPG — Работа №6: Шаблонные классы, паттерны «Состояние» и «Синглтон» (C++17)

Репозиторий: https://github.com/Adyingman/MMO_RPG_OOP

## Архитектура сквозного проекта (Работы №1–6)
* `Attributes.hpp / .cpp` (Лаба 1) — классы атрибутов (`Health`, `Armor`, `Attack`) с инкапсуляцией и проверкой инвариантов.
* `Unit.hpp / .cpp` (Лаба 1–5) — абстрактный `Unit` (`IObservable`), 3 категории, 6 видов юнитов, боевое взаимодействие, `operator<<` и восстановление состояния (`restoreState`).
* `UnitFactory.hpp / .cpp` (Лаба 1) — порождающий паттерн **Factory Method**.
* `GameField.hpp / .cpp` (Лаба 1–5) — игровое поле с единым источником истины, глубоким копированием и собственным итератором.
* `Observer.hpp` (Лаба 2) — паттерн **Observer** для уведомления базы о событиях юнитов.
* `Terrain.hpp / .cpp` (Лаба 2) — ландшафт (`Plain`, `Forest`, `Swamp`), `TerrainMap` и паттерн **Proxy** (`TerrainProxy`).
* `NeutralObject.hpp / .cpp` (Лаба 2–5) — нейтральные объекты (`TreasureChest`, `Trap`, `Altar`, `EnergySource`), паттерн **Strategy**, перегруженные операторы и `operator<<`.
* `Building.hpp / .cpp` и `Base.hpp / .cpp` (Лаба 2–5) — база (`IObserver`), модель зданий (`Building`), единый учёт ресурсов, исследований и восстановление состояния.
* `GameMediator.hpp / .cpp` и `GameFacade.hpp / .cpp` (Лаба 3–6) — паттерны **Mediator** и **Facade**, единая точка входа для всех операций.
* `Command.hpp / .cpp` и `Handler.hpp / .cpp` (Лаба 3–6) — паттерны **Command** и **Chain of Responsibility**, включая команды `start_game`, `next_turn`, `end_game`.
* `LogEvent.hpp / .cpp`, `LogFormatter.hpp / .cpp`, `Logger.hpp / .cpp`, `LoggingProxy.hpp / .cpp` (Лаба 4) — подсистема логирования (RAII, `Adapter`, `Proxy`).
* `GameMemento.hpp / .cpp`, `GameEngine.hpp / .cpp`, `FileValidator.hpp / .cpp`, `GamePersistence.hpp / .cpp` (Лаба 5) — сериализация снимка (`Memento`), RAII для файлов и детерминированная контрольная сумма **CRC32**.
* `GameSessionState.hpp` (Лаба 6) — контекст игровой сессии, объединяющий подсистемы Лаб 1–5 с очками игроков, контрольными точками и счётчиком волн.
* `IGameRules.hpp`, `GameRulesImpl.hpp / .cpp` (Лаба 6) — интерфейс правил `IGameRules` и два игровых режима: `CaptureTerritoryRules` (захват 3–5 контрольных точек) и `SurvivalRules` (выживание против 15 усиливающихся волн врагов с боссом).
* `TurnState.hpp / .cpp` (Лаба 6) — паттерн **Состояние (State)**: абстрактный `ITurnState` и реализации `TurnStartState`, `WaitingForActionState`, `TurnEndState`, `GameOverState`.
* `Game.hpp` (Лаба 6) — шаблонный класс `Game<Rules, Players>` с частичной специализацией `Game<Rules, 2>` для соревновательного режима 2 игроков и потокобезопасным **Синглтоном (Singleton)**.
* `main.cpp` — демонстрация сценариев №1–4 Лабы 6 (режимы 1 и 2 игроков, выживание, переходы состояний и проверка единственности экземпляра синглтона).

## Ключевые архитектурные решения Лабы 6
1. **Параметризация и частичная специализация (`Game<Rules, Players>`):** Первичный шаблон реализует одиночный режим (`Players = 1`), а частичная специализация `Game<Rules, 2>` добавляет поочерёдную смену активного игрока (`1 -> 2 -> 1`), подсчёт раундов по завершении хода второго участника и раздельный учёт очков (`scores[0]`, `scores[1]`).
2. **Паттерн «Синглтон» и политика повторной конфигурации:** Экземпляр `Game<Rules, Players>::getInstance(...)` создаётся через потокобезопасную локальную `static`-переменную (синглтон Майерса) с удалёнными операциями копирования и перемещения (`= delete`). Повторный вызов `getInstance` возвращает ту же игровую сессию, явно обновляя её правила через `reconfigure(...)`.
3. **Паттерн «Состояние» (`ITurnState`):** Управление этапами хода инкапсулировано в состояниях `TurnStartState` -> `WaitingForActionState` -> `TurnEndState` -> `GameOverState`. Переходы выполняются через `Game::changeState(...)` с вызовом `exit()` у прежнего состояния, `enter()` у нового и записью перехода в `LoggingProxy`.

## Сборка и запуск из командной строки
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Attributes.cpp Unit.cpp UnitFactory.cpp GameField.cpp Terrain.cpp NeutralObject.cpp Building.cpp Base.cpp LogEvent.cpp LogFormatter.cpp Logger.cpp LoggingProxy.cpp GameMemento.cpp GameEngine.cpp FileValidator.cpp GamePersistence.cpp GameMediator.cpp GameFacade.cpp Command.cpp Handler.cpp GameRulesImpl.cpp TurnState.cpp main.cpp -o mmo_rpg
./mmo_rpg
```