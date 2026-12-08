# AGENTS.md — GameMYX (ZX Spectrum Next)

Полное описание проекта для передачи контекста в новый чат/сессию.
Читать целиком перед любой работой. Всё ниже проверено на текущем состоянии репозитория.

---

## 1. Что это

**GameMYX** — игровой движок для **ZX Spectrum Next** (в перспективе — и другие платформы),
написанный на **C + Z80 Assembly**. Репозиторий содержит движок, импортер ассетов,
просмотрщик карты памяти и пример игры («New Year game»).

- Git-репозиторий: `origin = https://github.com/valencoder/gamemyx.git`, ветка `master`.
- Лицензия кода: 3-clause BSD (DrunkFly Team, 2021). Часть файлов/ассетов — под своими лицензиями
  (см. `README.md`).
- **Внимание:** проект самодостаточен — свой z88dk лежит в `Tools/z88dk/`
  (`zcc` v17450-9965a76-**20210207**). Он **НЕ использует** ночной z88dk из родительского
  воркспейса `zx_next/Z88DK_20260908`. Не смешивать.

---

## 2. Окружение и инструменты

ОС: **Windows / PowerShell**. Все сборки — через `.cmd`-батники (они сами настраивают PATH).

Локальные инструменты (всё уже лежит в репозитории, ничего ставить не надо):

| Путь | Назначение |
|------|-----------|
| `Tools/z88dk/` | кросс-компилятор z88dk (`zcc`, `z80asm`), целевая платформа `+zxn` |
| `Tools/tcc/` | TinyCC — компилятор для **host-утилит** (Importer, MMapView) |
| `Tools/cmake/` | CMake |
| `Tools/make/` | `mingw32-make` (GNU make) |
| `Tools/nextsync/` | утилита синхронизации с железом/эмулятором Next |

Компилятор C-кода таргета: **SDCC** (через z88dk, `-clib=sdcc_iy`).
Host-утилиты собираются TinyCC (`Build/tcc.cmake`).

---

## 3. Сборка

### 3.1 ZX Spectrum Next → `.nex` (главная цель)

```powershell
cd <repo>
cmd /c build_next.cmd
```

`build_next.cmd`:
1. `PATH += Tools\z88dk\bin;Tools\tcc`, `ZCCCFG = Tools\z88dk\lib\config`.
2. cmake-конфиг в `Build/CMake.Next/` (генератор «MinGW Makefiles»,
   `-DCMAKE_TOOLCHAIN_FILE=Build/z88dk.cmake -DTARGET_ZXNEXT=YES -DCMAKE_MAKE_PROGRAM=Tools/make/mingw32-make`).
3. `mingw32-make`.
4. `copy Build\Sync\Build\GameMyx.nex Z:\` — копия на устройство Next.
   **Если диск `Z:` не подключён — этот шаг падает.** Для «просто собрать» он не нужен.

### 3.2 SDL2 (host, для отладки на PC) — опционально

```powershell
cmd /c build_mingw.cmd        # MinGW + SDL2 -> Build/CMake.MinGW/
cmd /c build_msvc2019.cmd     # MSVC 2019 + SDL2 -> Build/CMake.MSVC2019/
```
Требуют SDL2 в `Build/SDL2/`. В этой рабочей копии основной сценарий — ZX Next.

### 3.3 Что считается успехом

Сборка «правильная», если процесс отработал без ошибок и существует `Build/CMake.Next/gamemyx.nex`
(байты 0..7 == `NextV1.1`, `NumBanksToLoad` в норме). Тест-набора в проекте нет.

### 3.4 Куда кладутся артефакты

| Файл | Описание |
|------|----------|
| `Build/CMake.Next/gamemyx.nex` | итоговый образ (OUTPUT_NAME = имя папки = `gamemyx`) |
| `Build/Sync/Build/GameMyx.nex` | копия для синхронизации (POST_BUILD) |
| `Build/CMake.Next/gamemyx.map` | большой дамп символов z80asm |
| `Build/MemoryMap.txt` | сводка по секциям/банкам (генерит `MMapView.exe` из `.map`) |

---

## 4. Структура каталогов

```
gamemyx/
  build_next.cmd            сборка под ZX Next (главное)
  build_mingw.cmd           сборка под SDL2 (MinGW)
  build_msvc2019.cmd        сборка под SDL2 (MSVC)
  config.h                  лимиты движка (MAX_COLLISION_*, MAX_ANIMATED_SPRITES, ENABLE_*)
  mmap.h                    #pragma output для CRT/линкера (startup, SP, heap, __MMAP)
  mmap.inc                  карта секций/банков (передаётся через -Cm)
  Engine/                   движок (C + asm), компилируется в 2 статические либы
  Game/                     код конкретной игры
  Data/                     исходные ассеты (png/tmx/tsx/fnt/pt3) + Data/CMakeLists.txt
  Importer/                 host-утилита: исходники ассетов -> C-массивы по банкам
  MMapView/                 host-утилита: парсит .map -> Build/MemoryMap.txt
  Build/                    CMake-скрипты + (после сборки) сгенерированное
  Tools/                    z88dk, tcc, cmake, make, nextsync
```

### 4.1 Движок — `Engine/` (подкаталоги = модули)

| Модуль | Что внутри |
|--------|-----------|
| `Core/` | инициализация, главный цикл, HUD, cleanup; `Core/ZXNext/` — init/interrupt на asm |
| `Render/` | Layer2, палитра, спрайты, тайлы; `Render/ZXNext/` — нативная реализация hardware Next |
| `Maps/` | загрузка карт, обработка объектов (`MYX_LoadMap`) |
| `Sprites/AnimSprites/` | аппаратные и анимированные спрайты |
| `Collisions/` | прямоугольные коллизии, коллизии с тайлмапом 16x16 |
| `Text/` | отрисовка строк/параграфов, шрифты |
| `Dialogs/` | диалоговые пузыри, спикеры (`_Assets` генерит `bank6.c`) |
| `Music/` | PT3-плеер; `Music/ZXNext/` — asm |
| `Input/` | клавиатура/геймпады; `Input/ZXNext/` — asm |
| `Quests/`, `Inventory/` | квесты и инвентарь |
| `Asserts/` | assert-экран |

Публичный API движка — префикс `MYX_` (объявлен в `Engine/engine.h`).
Платформенный код разнесён по `ZXNext/` и `SDL2/` подпапкам.

### 4.2 Игра — `Game/`

| Файл | Роль |
|------|------|
| `main.c` | точка входа, инициализация, главный игровой цикл |
| `level.c/.h` | `GAME_LoadLevel`, `GAME_RunLevel` (загрузка карты, цикл уровня) |
| `player.c/.h` | игрок: `GAME_InitPlayer`, `GAME_UpdatePlayer`, `GAME_IsPlayerAlive`, жизни |
| `character.c/.h` | общая модель персонажа: движение/коллизии/атака/смерть/анимация |
| `Data/data.c` | подключает сгенерированные ассеты, `GAME_LoadData`; **единственное** определение `SwordsmanData` |
| `Data/data.h` | прототипы данных и карт |
| `Data/swordsman.h` | описание анимаций игрока (не массив по умолчанию — см. §7) |

### 4.3 Ассеты — `Data/`

Исходники: PNG-спрайты (`MiniWorldSprites/`, `Hearts/`, `death.png`, `control.png`),
карты Tiled (`.tmx`: `New_Year_Home`, `New_Year_Forest`), тайлсеты (`.tsx`),
шрифты BMFont (`BitPotion/`), музыка PT3 (`Music/`).
Все правила импорта — в **`Data/CMakeLists.txt`** (6 блоков `IMPORTER(...)`).

---

## 5. Конвейер ассетов (Importer)

`Importer` — **консольная** утилита (не GUI), собирается TinyCC в `Build/Importer/Importer.exe`.
Она читает исходники и пишет C-файлы по банкам + `.h`-заголовки с `#define <NAME>_BANK N`.

Запуск без аргументов печатает справку (добавлено в этой сессии); `-help`/`-h` — то же.
Опции (см. `Importer/main.c`):
`-outpath`, `-startbank`, `-loadimage`, `-area8x8/-area16x16/-area`, `-histogram`,
`-transparent`, `-palette4`, `-outpalette4`, `-outsprite4/-outsprite8/-outbitmap`,
`-loadtsx`, `-loadtmx`, `-outmaps`, `-outtiles4`, `-loadfnt`, `-outfontlist`,
`-outsymlist`, `-loadpt3 <file> <symbol>`.

### 5.1 Как распределяются банки (важно!)

- Каждый блок `IMPORTER(...)` в `Data/CMakeLists.txt` — **отдельный запуск процесса**.
- Внутри одного запуска нумерация: `-startbank N` задаёт первый банк, дальше идёт
  автоинкремент при переполнении: `allocBank()` в `Importer/output.c:48-73`
  (если `currentBankSize + size > 16384` → `currentBank++`).
- Импортер **НЕ читает** ранее сгенерированные `bank*.c` и ничего из них не «высчитывает».
  Всё состояние — в памяти (`currentBank`, `currentBankSize`), заново каждый запуск.
  Номера банков фиксируются только в сгенерированных `.h` (макросы `*_BANK`).
- `-startbank` в блоках заданы **вручную и неравномерно**, поэтому номера идут с пропусками.

Текущее закрепление (согласно `Data/CMakeLists.txt`):

| Блок | `-startbank` | Сгенерированные банки |
|------|-------------|-----------------------|
| Диалоговые пузыри (`Engine/Dialogs/_Assets`) | (свой) | `bank6.c` |
| Home: тайлсет+карта+шрифты | 7 | `bank7.c` |
| Forest: тайлсет+карта | 8 | `bank8.c` (+`bank9.c` — переполнение карты) |
| Музыка (PT3) | 14 | `bank14.c` |
| Сердца | 15 | `bank15.c` |

**Банки 10–13 не используются** — их просто пропустили, задав музыке сразу 14.
Это не баг импортера, а ручное распределение.

### 5.2 Где какие данные в рантайме (по `Build/MemoryMap.txt`)

| Банк | Содержимое |
|------|-----------|
| 1 | весь игровой C-код (`code_compiler`), `SwordsmanData`, MapInfo, палитра, строки (`rodata_compiler`) |
| 3 | PT3-плеер: код (`BANK_3_LO`) + переменные (`BANK_3_HI`) |
| 6 | битмапы диалоговых пузырей |
| 7 | тайлсет «дом» + карта Home + шрифты |
| 8 | тайлсет Forest |
| 9 | данные карты Forest |
| 14 | PT3-модуль музыки |
| 15 | битмапы сердец |

Код движка и небанковая часть: `0x8000..~0xA563`; `MYX_STARTUP` — `0xC000`.

---

## 6. Карта памяти и банкинг

- `mmap.h` — `#pragma output` для CRT/линкера, подключается при линковке через
  `-pragma-include:mmap.h`:
  `CRT_ORG_CODE=0x8184`, `REGISTER_SP=0x8300`, `CLIB_MALLOC_HEAP_SIZE=0`,
  `CLIB_STDIO_HEAP_SIZE=0`, `__MMAP=-1`.
- `mmap.inc` — карта секций (`-Cm`, `-I<root>`), задаёт `org` для секций:
  - общие/движок: `MYX_INTVECTORS` (0x8000), `MYX_INTENTRY`, `CODE` (0x8300),
    `MYX_CORE/…/MYX_INVENTORY`, `bss_*`;
  - `MYX_STARTUP` (0xC000);
  - банки: `BANK_1` (0xC000, туда же `code_compiler`/`data_compiler`/`rodata_compiler`/`BSS_UNINITIALIZED`),
    `BANK_3_LO/HI`, `BANK_4_LO/HI`, `BANK_6..BANK_15` (каждый `org 0xC000`).
- Переключение окон MMU в рантайме — через `ZXN_WRITE_REG(REG_MMUx, bank)` / `ZXN_WRITE_MMUx()`
  (см. `Engine/Render/ZXNext/`, `Engine/Maps/`). Банк, где лежит исполняемый код или SP,
  переключать нельзя.
- Сгенерированные `bankN.c` содержат `#pragma codeseg BANK_N` / `#pragma constseg BANK_N`.
- Итоговые флаги линковки (`Build/z88dk.cmake` + `Build/CMakeLists.txt`):
  `zcc +zxn -clib=sdcc_iy -startup=31 --opt-code-size -pragma-include:mmap.h -Cm -I<root>
  <objs> -o gamemyx.nex -lEngine -lEngine2`, плюс `-m -create-app -subtype=nex`.

---

## 7. Известные проблемы / хрупкие места (по приоритету)

### A. Сборка (кусается чаще всего)
1. **Список банков в `Build/CMakeLists.txt` жёсткий** (строки 244-268, метки `# FIXME`):
   `bank6/7/8/9/14/15.c` перечислены вручную (`GENERATED` + вход в `add_executable(Game ...)`).
   `bank16.c` закомментирован. Новый ассет, переполнивший банк, сгенерит `bankN.c`,
   которого нет в списке → линк падает.
2. **`mmap.inc` тоже ручной**: секции определены только `BANK_1..BANK_15`. Новый банк > 15 →
   `z80asm: Section ... 16k boundary`.
3. **`IMPORTER_TARGET`** (`Build/CMakeLists.txt:90`) отслеживает зависимости только по `.h`;
   `.c`-банки помечены `GENERATED` вручную и держатся на `add_dependencies(Game Assets)`.
4. **Удаление `Importer/`** ломает сборку: `build_for_host(Importer)` всегда зовёт cmake на
   `${ROOT_DIR}/Importer`. Удалять можно только `Build/Importer/` (выходную папку).

> Приоритет №1 на будущее: автоподхват сгенерированных `bank*.c` + автогенерация/проверка
> секций `mmap.inc`, чтобы добавление ассета не требовало ручной правки CMake.

### B. Латентные баги
5. `Engine/Dialogs/drawbubble.c:37` — передан `BUBBLELEFT_BANK` для `BubbleRight`
   (сейчас оба = 6, потому работает; при переезде битмапов в разные банки — сломается).
6. Сгенерированные `ForestMaps.h`/`InsideMaps.h`/`Fonts.h` содержат **определения**
   `const ... = {...}` (не `extern`). Работает, только пока их включает ровно один `.c`
   (`Game/Data/data.c`). Тот же класс проблемы, что чинили у `swordsman.h`.

### C. Качество игры/кода
7. Полутайловые коллизии не реализованы (`Engine/Collisions/tilemap16x16.c`); персонаж
   «дёргается/застревает» на границах тайлов, нет скольжения вдоль стен. (`todo.txt:1`)
8. Хардкод атаки/таймеров в `Game/character.c:134-168` (`timer 8..24`, смещения 8/16, `== 32`).
9. Блокирующие нотификации квестов (`Engine/Quests/notification.c:15`): стоп игры до нажатия.
10. Квадратичные коллизии (`Engine/Collisions/_common.c:24`, O(n²) по прямоугольникам).
11. Прочее по `FIXME`: SDL2-пути (`Render/_private.h:28`, `Render/SDL2/sprites.c:108`,
    `Input/SDL2/_common.c`), `Core/ZXNext/init.c:22` (регистр 9), буферы ассертов/квестов.
    Актуальность SDL2-замечаний — только при сборках для ПК.

Полный список задач — `todo.txt`.

---

## 8. Что уже исправлено в этой сессии (контекст)

1. **`Game/level.c`** — не включал `player.h`; вызовы `GAME_InitPlayer(px,py)` и др. давали
   ошибку SDCC «implicit declaration / too many parameters». Добавлен `#include "player.h"`.
2. **`Game/Data/swordsman.h`** — был `static const byte SwordsmanData[]`, а `data.h` включался
   в 5 TU (`data.c`, `character.c`, `level.c`, `main.c`, `player.c`) → 5 копий по ~4.5KB
   в `BANK_1/rodata_compiler`, переполнение банка на 5202 байта. Теперь тело массива
   компилируется один раз (`#define SWORDSMAN_DATA_DEFINE` в `data.c`), остальные получают
   `extern const byte SwordsmanData[];`.
3. **`Importer/main.c`** — добавлена справка: без аргументов и по `-help`/`-h` печатается
   список опций (раньше пустой запуск молча ничего не делал).

После этих правок `cmd /c build_next.cmd` проходит, `gamemyx.nex` собирается
(сигнатура `NextV1.1`, 10 банков).

---

## 9. Правила работы с кодом

- Всё собирать через `.cmd`-батники (они настраивают PATH/ZCCCFG). Не звать `zcc` напрямую
  в чистом шелле.
- Не смешивать платформенные папки: `Engine/**/ZXNext/*` только для Next,
  `Engine/**/SDL2/*` только для ПК.
- В заголовках **не** определять массивы/структуры без `extern`/include-guard защиты от
  дублирования (см. историю с `swordsman.h`) — SDCC молча размножает `static`/`const` по TU.
- Добавляешь ассет → проверь затронутые номера банков: `-startbank` в `Data/CMakeLists.txt`,
  список `bank*.c` в `Build/CMakeLists.txt`, секции в `mmap.inc`, лимит 16KB на банк
  (сводка — `Build/MemoryMap.txt`).
- Комментарии в коде не добавлять без запроса. Стиль — как в соседних файлах.
- Не коммитить без явной просьбы. Перед коммитом: `git status`, `git diff`, `git log`.
