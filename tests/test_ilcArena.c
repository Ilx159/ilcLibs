#define ILCARENA_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcArena.h"
#include "ilcTypes.h"

test(arena_create_destroy) {
  arena_t a = arenaCreate(1024);
  assertNotNull(a.arena);
  assertEq(a.size, (size_t)1024);
  assertEq(a.offset, (size_t)0);
  arenaDestroy(&a);
  assertNull(a.arena);
}

test(arena_alloc) {
  arena_t a = arenaCreate(64);
  int *p = (int*)arenaAlloc(&a, sizeof(int) * 4);
  assertNotNull(p);
  assertEq(a.offset, (size_t)(sizeof(int) * 4));
  p[0] = 42;
  p[1] = 99;
  assertEq(p[0], 42);
  assertEq(p[1], 99);
  arenaDestroy(&a);
}

test(arena_reset) {
  arena_t a = arenaCreate(64);
  arenaAlloc(&a, 32);
  assertEq(a.offset, (size_t)32);
  arenaReset(&a);
  assertEq(a.offset, (size_t)0);
  arenaDestroy(&a);
}

test(arena_multiple_alloc) {
  arena_t a = arenaCreate(64);
  void *p1 = arenaAlloc(&a, 16);
  void *p2 = arenaAlloc(&a, 16);
  void *p3 = arenaAlloc(&a, 16);
  assertNotNull(p1);
  assertNotNull(p2);
  assertNotNull(p3);
  assertEq(a.offset, (size_t)48);
  arenaDestroy(&a);
}

test(arena_no_overlap) {
  arena_t a = arenaCreate(64);
  char *p1 = arenaAlloc(&a, 8);
  char *p2 = arenaAlloc(&a, 8);
  char *p3 = arenaAlloc(&a, 8);
  assertTrue(p2 >= p1 + 8); // blocks must not overlap
  assertTrue(p3 >= p2 + 8);
  assertEq(a.offset, (size_t)24);
  arenaDestroy(&a);
}

int main() {
  runTest(arena_create_destroy);
  runTest(arena_alloc);
  runTest(arena_reset);
  runTest(arena_multiple_alloc);
  runTest(arena_no_overlap);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
