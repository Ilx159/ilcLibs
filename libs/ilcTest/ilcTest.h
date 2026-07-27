#ifndef ILCTEST_H
#define ILCTEST_H

#include <stdio.h>
#include <string.h>

static int _tPassed = 0;
static int _tFailed = 0;

#define test(name) static void name(void)

#define runTest(name)                                                          \
  do {                                                                         \
    int _before = _tFailed;                                                    \
    printf("Running %s... ", #name);                                           \
    name();                                                                    \
    if (_tFailed == _before) {                                                 \
      printf("\033[0;32mOK\033[0m\n");                                         \
      _tPassed++;                                                              \
    } else {                                                                   \
      printf("\033[0;31mFAIL\033[0m\n");                                       \
    }                                                                          \
  } while (0)

#define testSummary()                                                          \
  do {                                                                         \
    printf("\n%d passed, %d failed out of %d\n", _tPassed, _tFailed,           \
           _tPassed + _tFailed);                                               \
  } while (0)

#define assertTrue(expr)                                                       \
  do {                                                                         \
    if (!(expr)) {                                                             \
      _tFailed++;                                                              \
      printf("  \033[0;31m-> %s:%d: assertTrue(%s) failed\033[0m\n",           \
             __FILE__, __LINE__, #expr);                                        \
      return;                                                                  \
    }                                                                          \
  } while (0)

#define assertEq(a, b)                                                         \
  do {                                                                         \
    if ((a) != (b)) {                                                          \
      _tFailed++;                                                              \
      printf("  \033[0;31m-> %s:%d: assertEq(%s, %s) failed\033[0m\n",         \
             __FILE__, __LINE__, #a, #b);                                       \
      printf("    expected: %ld\n", (long)(b));                                 \
      printf("    actual:   %ld\n", (long)(a));                                 \
      return;                                                                  \
    }                                                                          \
  } while (0)

#define assertStrEq(s1, s2)                                                    \
  do {                                                                         \
    if (strcmp((s1), (s2)) != 0) {                                             \
      _tFailed++;                                                              \
      printf("  \033[0;31m-> %s:%d: assertStrEq(%s, %s) failed\033[0m\n",      \
             __FILE__, __LINE__, #s1, #s2);                                     \
      printf("    expected: \"%s\"\n", (s2));                                   \
      printf("    actual:   \"%s\"\n", (s1));                                   \
      return;                                                                  \
    }                                                                          \
  } while (0)

#define assertNull(ptr)                                                        \
  do {                                                                         \
    if ((ptr) != NULL) {                                                       \
      _tFailed++;                                                              \
      printf("  \033[0;31m-> %s:%d: assertNull(%s) failed\033[0m\n",           \
             __FILE__, __LINE__, #ptr);                                         \
      printf("    ptr is non-NULL\n");                                          \
      return;                                                                  \
    }                                                                          \
  } while (0)

#define assertNotNull(ptr)                                                     \
  do {                                                                         \
    if ((ptr) == NULL) {                                                       \
      _tFailed++;                                                              \
      printf("  \033[0;31m-> %s:%d: assertNotNull(%s) failed\033[0m\n",        \
             __FILE__, __LINE__, #ptr);                                         \
      printf("    ptr is NULL\n");                                              \
      return;                                                                  \
    }                                                                          \
  } while (0)

#endif