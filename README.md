# CVM — Custom Virtual Machine

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

**EN:** A tiny stack-based virtual machine written in pure C (~373 lines).
**RUS:** Крошечная стековая виртуальная машина на чистом C (~373 строки).

---

## Table of Contents / Содержание

- [Features / Возможности](#features--возможности)
- [Build / Сборка](#build--сборка)
- [Usage / Использование](#usage--использование)
- [Instruction Set / Набор инструкций](#instruction-set--набор-инструкций)
- [Example / Пример](#example--пример)
- [Use Cases / Применения](#use-cases--применения)
- [Project Structure / Структура проекта](#project-structure--структура-проекта)
- [License / Лицензия](#license--лицензия)

---

## Features / Возможности

**EN:**
- 8-bit stack machine with intentional wrap-around arithmetic
- 14 base opcodes + 14 blocking (`B_*`) variants
- Direct memory access (`LOAD` / `STORE`) over the bytecode itself
- Self-modifying code via `STORE`
- Unconditional jump (`JMP`)
- Simple assembler with `#` comments and `@` (blocking) prefix
- CLI with `-ss` / `--show-stack` flag
- No dependencies beyond libc
- ~373 lines of readable C

**RUS:**
- 8-битная стековая машина с намеренным переполнением
- 7 базовых опкодов + 7 блокирующих (`B_*`) вариантов
- Прямой доступ к памяти (`LOAD` / `STORE`) поверх самого байткода
- Самомодифицирующийся код через `STORE`
- Безусловный прыжок (`JMP`)
- Простой ассемблер с `#`-комментариями и префиксом `@` (блокировка)
- CLI с флагом `-ss` / `--show-stack`
- Никаких зависимостей кроме libc
- ~373 строки читаемого C

---

## Build / Сборка

    make          # build ./cvm
    make run ARGS="program.cvm"   # build and run
    make clean    # remove .o and binary
    make o_clean  # remove only .o files

**Requirements / Требования:** GCC or Clang, `make`. C99 or newer.

---

## Usage / Использование

    ./cvm [-ss|--show-stack] file1 [file2 ...]

| Flag | EN | RUS |
|---|---|---|
| `-ss`, `--show-stack` | Print stack after each program | Печатать стек после каждой программы |

**Example / Пример:**

    $ ./cvm -ss program.cvm
    stack: 5

---

## Instruction Set / Набор инструкций

| Opcode | EN | RUS |
|---|---|---|
| `PUSH n` | Push `n` onto stack | Положить `n` на стек |
| `POP` | Pop top of stack | Снять верхушку стека |
| `ADD` | Pop 2, push `a + b` | Снять 2, положить `a + b` |
| `SUB` | Pop 2, push `a - b` | Снять 2, положить `a - b` |
| `MUL` | Pop 2, push `a * b` | Снять 2, положить `a * b` |
| `DIV` | Pop 2, push `a / b` | Снять 2, положить `a / b` |
| `PRINT` | Print top (peek) | Напечатать верх (без снятия) |
| `STORE addr val` | Write `val` to memory at `addr` | Записать `val` в память по адресу `addr` |
| `LOAD addr` | Push `in[addr]` onto stack | Положить `in[addr]` на стек |
| `JMP addr` | Unconditional jump to `addr` | Безусловный прыжок на `addr` |
| `HALT` | Stop execution | Остановить выполнение |

**Blocking variants / Блокирующие варианты:** `@PUSH`, `@POP`, `@ADD`, `@SUB`, `@MUL`, `@DIV`, `@PRINT`, `@STORE`, `@LOAD`, `@HALT`

**EN:** Execute **only if the top of stack is not zero**. Otherwise skip.
**RUS:** Выполняются **только если верхушка стека не равна нулю**. Иначе пропускаются.

**Comments / Комментарии:** `#` to end of line.
`#` до конца строки.

---

## Example / Пример

`program.cvm`:

    # (2 + 3) * 4
    PUSH 2
    PUSH 3
    ADD
    PUSH 4
    MUL
    PRINT
    HALT

    $ ./cvm program.cvm
    20

**Blocking example / Пример с блокировкой:**

    PUSH 0
    @PRINT      # skipped: top is 0
    PUSH 42
    @PRINT      # printed: top is 42
    HALT

Output / Вывод:

    42

**Memory example / Пример с памятью:**

    STORE 100 42    # write 42 to memory[100]
    LOAD 100        # read it back
    PRINT
    HALT

Output / Вывод:

    42

**Self-modifying code / Самомодифицирующийся код:**

    STORE 0 HALT    # overwrite the first instruction with HALT
    JMP 0           # jump there — stops immediately

**EN:** After `JMP 0`, the VM executes the rewritten `HALT` at address 0.
**RUS:** После `JMP 0` VM выполняет переписанный `HALT` по адресу 0.

---

## Use Cases / Применения

### 1. Mini scripts / Мини-скрипты

**EN:** CVM is small enough to embed as a scripting engine for tiny tasks — configuration-driven computation, simple state machines, or educational demos. The ~373-line footprint means you can read the whole thing in an evening and audit every instruction.

**RUS:** CVM достаточно мала, чтобы встраивать её как скриптовый движок для мелких задач — вычисления по конфигу, простые конечные автоматы, учебные демо. ~373 строки означают, что вы прочитаете весь код за вечер и проверите каждую инструкцию.

    # Simple counter with blocking halt
    PUSH 10
    @HALT       # halts only if top != 0
    HALT

### 2. Learning from source / Обучение на исходном коде

**EN:** The whole VM fits on a few screens. You can trace every byte from source text to stack result. Ideal for understanding how real VMs (JVM, Lua, CPython, WebAssembly) work under the hood — same principles, fewer layers.

**RUS:** Вся VM помещается на нескольких экранах. Вы можете проследить каждый байт от текста до результата на стеке. Идеально для понимания, как работают настоящие VM (JVM, Lua, CPython, WebAssembly) — те же принципы, меньше слоёв.

**What you'll learn / Что вы изучите:**
- Stack machine architecture / Архитектура стековой машины
- Bytecode generation (lexer → assembler) / Генерация байткода (лексер → ассемблер)
- Instruction dispatch via `switch` / Диспетчеризация инструкций через `switch`
- 8-bit arithmetic and wrap-around / 8-битная арифметика и переполнение
- Conditional execution (`B_*` opcodes) / Условное выполнение (опкоды `B_*`)
- Direct memory access and self-modifying code / Прямой доступ к памяти и самомодифицирующийся код

### 3. Custom languages via lexer modification / Свои языки через изменение лексера

**EN:** The lexer (`lexer_cvm.c`) is a single function with a clear structure: skip whitespace → read word → match opcode → emit byte. Want a different syntax? Add a new `else if` branch. Want variables, labels, or macros? Extend the lexer and add new opcodes to the `enum` in `hcvm.h`. The VM core (`interp.c`) stays untouched.

**RUS:** Лексер (`lexer_cvm.c`) — одна функция с понятной структурой: пропустить пробелы → прочитать слово → сопоставить опкод → записать байт. Нужен другой синтаксис? Добавьте новую ветку `else if`. Нужны переменные, метки или макросы? Расширьте лексер и добавьте опкоды в `enum` в `hcvm.h`. Ядро VM (`interp.c`) остаётся нетронутым.

**Extension points / Точки расширения:**

| File | What to change | Что менять |
|---|---|---|
| `hcvm.h` | Add opcodes to `enum` | Добавить опкоды в `enum` |
| `lexer_cvm.c` | Add `else if` branches for new keywords | Добавить `else if` для новых слов |
| `interp.c` | Add `case` branches for new opcodes | Добавить `case` для новых опкодов |

**EN:** This makes CVM a perfect starting point for a toy language: Pascal-like, Forth-like, or your own DSL.

**RUS:** Это делает CVM идеальной отправной точкой для учебного языка: в стиле Pascal, Forth или собственного DSL.

---

## Project Structure / Структура проекта

    .
    ├── hcvm.h         # EN: types, opcodes, prototypes | RUS: типы, опкоды, прототипы
    ├── lexer_cvm.c    # EN: assembler (text → bytecode)   | RUS: ассемблер (текст → байткод)
    ├── interp.c       # EN: VM core (bytecode → stack)    | RUS: ядро VM (байткод → стек)
    ├── cvm.c          # EN: CLI entry point               | RUS: точка входа CLI
    ├── Makefile       # EN: build rules                   | RUS: правила сборки
    └── README.md      # EN: this file                     | RUS: этот файл

**Data flow / Поток данных:**

    source text  →  [lexer_cvm.c]  →  bytecode  →  [interp.c]  →  stack snapshot
    исходный текст → [lexer_cvm.c] →  байткод   →  [interp.c]  →  снимок стека

---

## License / Лицензия

**EN:** This project is licensed under the **GNU General Public License v3.0**. See [LICENSE](LICENSE) for the full text.

**RUS:** Проект распространяется под лицензией **GNU General Public License v3.0**. Полный текст — в файле [LICENSE](LICENSE).

---

**EN:** Contributions welcome. Fork, modify, learn, share.
**RUS:** Вклад приветствуется. Форкайте, меняйте, учитесь, делитесь.