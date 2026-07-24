# ILC — I Love C Libraries

Ecosystem of header-only C libraries for the ILC package manager.

---

## Directory Structure

```
libs/
├── ilcTypes/              Type aliases (u8, i32, f64...) and vector structs
│   ├── ilcTypes.h
│   └── .clang-format
├── ilcArray/              Dynamic arrays for all primitive types (X-Macro)
│   └── ilcArray.h
├── ilcFile/               File I/O — read, write, copy, move, delete
│   └── ilcFile.h
├── ilcDir/                Directory ops — create, delete, list, recursive
│   └── ilcDir.h
├── ilcString/             Dynamic strings (simple implementation)
│   └── ilcString.h
├── ilcArena/              Arena memory allocator
│   └── ilcArena.h
├── ilcMath/               Math utilities (sin/cos LUT, clamp, interpolate)
│   └── ilcMath.h
├── ilcTerminalInput/      Raw terminal input (raw mode)
│   └── ilcTerminalInput.h
├── ilcToml/               TOML parser
│   └── ilcToml.h
└── ilcTest/               Test macro (ILC_TEST_RUN)
    └── ilcTest.h
```

---

## Patterns & Conventions

These are the **standard patterns** used across all ILC libraries. Contributors must follow them.

### 1. Header-only with `IMPLEMENTATION` guard

Every library is a single `.h` file. Declarations are always visible; implementations are gated by a define:

```c
#ifndef LIBNAME_H
#define LIBNAME_H
// declarations
#ifdef LIBNAME_IMPLEMENTATION
// implementations
#endif
#endif
```

Usage by the consumer:

```c
#define ILCARRAY_IMPLEMENTATION
#include "ilcArray.h"
```

### 2. Central type dependency (`ilcTypes.h`)

All libraries depend on `ilcTypes.h` for portable aliases (`u8`, `i32`, `f64`, `vec2i`, `vec3f`, etc.). This is the **base** of the ecosystem.

### 3. X-Macros for code generation

Used where the same logic must be repeated for multiple types:

| Library | Macro | Generates |
|---|---|---|
| `ilcArray.h` | `XARR_TYPES` | `u8Arr_t`, `i32Arr_t` ... with 11 functions each |
| `ilcFile.h` | `XDATA_TYPES` | `u8FileRead`, `i32FileWrite` ... for each primitive type |

Pattern: `#define X(...)` → expand macro → `#undef X`

### 4. Naming conventions

| Category | Convention | Example |
|---|---|---|
| Types | `snake_case_t` | `fileInfo_t`, `str_t`, `arena_t` |
| Functions | `camelCase` | `fileOpen`, `dirCreate`, `strAppend` |
| Arrays (generated) | `{type}Arr{Action}` | `u8ArrPush`, `i32ArrSort` |
| File IO (generated) | `{type}File{Action}` | `u8FileRead`, `i32FileWrite` |
| Macros/constants | `UPPER_SNAKE_CASE` | `SHOW_HIDDEN`, `DONT_SHOW_HIDDEN` |

### 5. `ilc` prefix in filenames only

Headers are prefixed with `ilc` (`ilcArray.h`, `ilcFile.h`).

Most functions do **not** carry the `ilc` prefix. Exceptions are made only where naming conflicts with common libraries are likely:

- `ilcSInput` / `ilcInput` (in `ilcTerminalInput.h`)
- `ilcSin` / `ilcCos` (in `ilcMath.h`)

This is intentional: the ecosystem is meant to **assist**, not replace, other libraries.

### 6. Structs returned by value (no opacity)

All structs are public and returned by value:

```c
fileInfo_t fileOpen(char *path, char *mode);
str_t strNew(char *str);
arena_t arenaCreate(size_t size);
```

The caller sees the full struct definition.

### 7. Manual memory management

- `malloc` / `realloc` / `free` used directly
- Array growth: doubles capacity when full (`capacity == 0 ? 1 : capacity * 2`)
- Strings and paths: `strdup`, manual `malloc` copies

### 8. POSIX-only (Linux)

Libraries use POSIX APIs (`unistd.h`, `sys/stat.h`, `dirent.h`, `termios.h`).

Windows/macOS support is planned but not yet implemented.

### 9. `static inline` for small utilities

Simple helpers (`clamp`, `abs`) use `static inline`.

---

## Current Inconsistencies (to fix)

These were identified during a code review and should be corrected in future commits:

1. **`ilcFile.h`** — `#ifdef ILCFILE_IMPLEMENTATION` is commented out; implementation is **always** included regardless of the define.

2. **`ilcToml.h`** — Same issue: `// #ifdef ILCTOML_IMPLEMENTATION` is commented out.

3. **`ilcString.h`** — Line 153 has a commented `// #endif` that should be removed; the real `#endif` is on line 154.

4. **`ilcMath.h`** — Declares `ilcMathInit(void)` but implements `math_init(void)` (missing `ilc` prefix). Callers get an implicit declaration warning and linking fails.

5. **`ilcArena.h`** — Uses `assert()` but does not `#include <assert.h>`.

6. **`ilcFile.h`** — Line 132: `fopen(dest, "wb")` should use `new_path` instead of `dest` (the renamed path when a conflict exists).

---

## AI Contribution Policy

This project does **not** accept content written 100% by AI. AI tools are used only as an auxiliary aid to assist with thinking and organization, but they do not replace human ideas and judgment. Every contribution must reflect genuine human intent and understanding.