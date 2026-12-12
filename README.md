# ILC — I Love C Libraries

Ecosystem of header-only C libraries for the ILC package manager.

---

## Directory Structure

```
libs/
├── ilcTypes/              Type aliases (u8, i32, f64...) and vector structs
│   └── ilcTypes.h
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
├── ilcStack/              Stack LIFO with fixed capacity (X-Macro)
│   └── ilcStack.h
├── ilcQueue/              Circular queue with fixed capacity (X-Macro)
│   └── ilcQueue.h
├── ilcList/               Singly linked list for custom structs (X-Macro)
│   └── ilcList.h
└── ilcTest/               Test macros (test, runTest, assertEq...)
    └── ilcTest.h
```

---

## Installation

```sh
sudo ./install.sh
```

Copies every header to `/usr/local/include/ilcLibs/`, so a consumer just
includes the namespaced path — no `-I` flags needed:

```c
#include <ilcLibs/ilcTypes.h>
#include <ilcLibs/ilcArray.h>
#include <ilcLibs/ilcList.h>
#include <ilcLibs/ilcTest.h>
```

Without installing, point the compiler at the lib folder instead:

```sh
gcc -Ilibs/ilcTypes -Ilibs/ilcList my_program.c
```

---

## Patterns & Conventions

These are the **standard patterns** used across all ILC libraries. Contributors must follow them.

Use your ideas to make simple and performant code!

KISS.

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

**Exception:** `ilcTypes.h`, `ilcTest.h` and the X-Macro containers
(`ilcStack.h`, `ilcQueue.h`, `ilcList.h`) have no guard. They only declare
types and `static inline` functions, so they are included as-is and are safe
to use from several translation units.

### 2. Central type dependency (`ilcTypes.h`)

All libraries depend on `ilcTypes.h` for portable aliases (`u8`, `i32`, `f64`, `vec2i`, `vec3f`, etc.). This is the **base** of the ecosystem.

### 3. X-Macros for code generation

Used where the same logic must be repeated for multiple types:

| Library | Macro | Generates |
|---|---|---|
| `ilcArray.h` | `XARR_TYPES` | `u8Arr_t`, `i32Arr_t` ... with 11 functions each |
| `ilcFile.h` | `XDATA_TYPES` | `u8FileRead`, `i32FileWrite` ... for each primitive type |
| `ilcStack.h` | `XSTACK_TYPES` | `i32Stack_t`, `personStack_t` ... with 6 functions each |
| `ilcQueue.h` | `XQUEUE_TYPES` | `i32Queue_t`, `personQueue_t` ... with 7 functions each |
| `ilcList.h` | `XLIST_TYPES` | `i32List_t`, `personList_t` ... with 11 functions each |

Pattern: `#define X(...)` → expand macro → `#undef X`

### 4. Naming conventions

| Category | Convention | Example |
|---|---|---|
| Types | `snake_case_t` | `fileInfo_t`, `str_t`, `arena_t` |
| Functions | `camelCase` | `fileOpen`, `dirCreate`, `strAppend` |
| Arrays (generated) | `{type}Arr{Action}` | `u8ArrPush`, `i32ArrSort` |
| File IO (generated) | `{type}File{Action}` | `u8FileRead`, `i32FileWrite` |
| Containers (generated) | `{type}{Stack,Queue,List}{Action}` | `i32PushStack`, `i32Enqueue`, `i32AppendList` |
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
- Dont use stack memory, only if it's necessary

### 8. POSIX-only (Linux)

Libraries use POSIX APIs (`unistd.h`, `sys/stat.h`, `dirent.h`, `termios.h`).

Windows/macOS support is planned but not yet implemented.

### 9. `static inline` for small utilities

Simple helpers (`clamp`, `abs`) use `static inline`.

---

## Testing

Every library must have tests. Tests live in `tests/` and use the `ilcTest.h` lib to make they.

### Running

```sh
cd tests
./run_tests.sh
```

### Writing

Define `ILCXXX_IMPLEMENTATION` before including, then write test functions with `test(name)` and register them in `main()` with `runTest(name)`:

```c
#define ILCSTRING_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcString.h"

test(string_new_free) {
    str_t s = strNew("hello");
    assertStrEq(s.data, "hello");
    strFree(&s);
    assertNull(s.data);
}

int main() {
    runTest(string_new_free);
    testSummary();
    return _tFailed > 0 ? 1 : 0;
}
```

Compile with all needed library include paths:
```sh
gcc -I../libs/ilcTest -I../libs/ilcTypes -I../libs/ilcString test_ilcString.c
```


---

## AI Contribution Policy

This project does **not** accept content written 100% by AI. AI tools are used only as an auxiliary aid to assist with thinking and organization, but they do not replace human ideas and judgment. Every contribution must reflect genuine human intent and understanding.
