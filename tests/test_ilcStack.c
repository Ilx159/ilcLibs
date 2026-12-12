#include "ilcTest.h"
#include "ilcTypes.h"
#define XSTACK_TYPES X(i32, int) X(f64, double)
#include "ilcStack.h"

test(stack_lifo) {
  i32Stack_t s;
  i32CreateStack(&s, 4);
  assertTrue(i32EmptyStack(&s));
  i32PushStack(&s, 10);
  i32PushStack(&s, 20);
  i32PushStack(&s, 30);
  assertTrue(!i32EmptyStack(&s));
  assertEq(i32PopStack(&s), 30);
  assertEq(i32PopStack(&s), 20);
  assertEq(i32PopStack(&s), 10);
  assertTrue(i32EmptyStack(&s));
  free(s.data);
}

test(stack_full_drops_push) {
  i32Stack_t s;
  i32CreateStack(&s, 2);
  i32PushStack(&s, 1);
  i32PushStack(&s, 2);
  assertTrue(i32FullStack(&s));
  i32PushStack(&s, 3); // dropped, stack already full
  assertEq(i32PopStack(&s), 2);
  assertEq(i32PopStack(&s), 1);
  free(s.data);
}

test(stack_empty_pop_returns_zero) {
  i32Stack_t s;
  i32CreateStack(&s, 2);
  assertEq(i32PopStack(&s), 0);
  assertEq(i32PopStack(&s), 0);
  free(s.data);
}

test(stack_size_zero_always_full) {
  i32Stack_t s;
  i32CreateStack(&s, 0);
  assertTrue(i32FullStack(&s));
  assertTrue(i32EmptyStack(&s));
  i32PushStack(&s, 42); // rejected, no crash
  assertEq(i32PopStack(&s), 0);
  free(s.data);
}

test(stack_multiple_types) {
  i32Stack_t si;
  f64Stack_t sf;
  i32CreateStack(&si, 2);
  f64CreateStack(&sf, 2);
  i32PushStack(&si, 7);
  f64PushStack(&sf, 3.14);
  assertEq(i32PopStack(&si), 7);
  double d = f64PopStack(&sf);
  assertTrue(d > 3.13 && d < 3.15);
  free(si.data);
  free(sf.data);
}

int main() {
  runTest(stack_lifo);
  runTest(stack_full_drops_push);
  runTest(stack_empty_pop_returns_zero);
  runTest(stack_size_zero_always_full);
  runTest(stack_multiple_types);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
