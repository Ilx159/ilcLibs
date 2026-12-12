#define ILCARRAY_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcArray.h"
#include "ilcTypes.h"

test(array_new_free) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  assertEq(arr.length, (size_t)0);
  assertNotNull(arr.data);
  u8ArrFree(&arr);
  assertNull(arr.data);
}

test(array_push_pop) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 10);
  u8ArrPush(&arr, 20);
  u8ArrPush(&arr, 30);
  assertEq(arr.length, (size_t)3);
  assertEq(arr.data[0], 10);
  assertEq(arr.data[1], 20);
  assertEq(arr.data[2], 30);
  u8ArrPop(&arr);
  assertEq(arr.length, (size_t)2);
  assertEq(arr.data[0], 10);
  assertEq(arr.data[1], 20);
  u8ArrFree(&arr);
}

test(array_get_set) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 1);
  u8ArrPush(&arr, 2);
  u8ArrPush(&arr, 3);
  assertEq(u8ArrGet(&arr, 1), 2);
  u8ArrSet(&arr, 1, 99);
  assertEq(u8ArrGet(&arr, 1), 99);
  assertEq(u8ArrGet(&arr, 10), 0);
  u8ArrFree(&arr);
}

test(array_insert_remove) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 1);
  u8ArrPush(&arr, 3);
  u8ArrInsert(&arr, 1, 2);
  assertEq(arr.length, (size_t)3);
  assertEq(arr.data[0], 1);
  assertEq(arr.data[1], 2);
  assertEq(arr.data[2], 3);
  u8ArrRemove(&arr, 1);
  assertEq(arr.length, (size_t)2);
  assertEq(arr.data[0], 1);
  assertEq(arr.data[1], 3);
  u8ArrFree(&arr);
}

test(array_contains_find) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 10);
  u8ArrPush(&arr, 20);
  u8ArrPush(&arr, 30);
  assertTrue(u8ArrContains(&arr, 20));
  assertTrue(!u8ArrContains(&arr, 99));
  assertEq(u8ArrFind(&arr, 20), (size_t)1);
  assertEq(u8ArrFind(&arr, 99), (size_t)-1);
  u8ArrFree(&arr);
}

test(array_reverse) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 1);
  u8ArrPush(&arr, 2);
  u8ArrPush(&arr, 3);
  u8ArrReverse(&arr);
  assertEq(arr.data[0], 3);
  assertEq(arr.data[1], 2);
  assertEq(arr.data[2], 1);
  u8ArrFree(&arr);
}

test(array_fill) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 0);
  u8ArrPush(&arr, 0);
  u8ArrPush(&arr, 0);
  u8ArrFill(&arr, 42);
  assertEq(arr.data[0], 42);
  assertEq(arr.data[1], 42);
  assertEq(arr.data[2], 42);
  u8ArrFree(&arr);
}

static u8 doubleIt(u8 x) { return x * 2; }

test(array_map) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 1);
  u8ArrPush(&arr, 2);
  u8ArrPush(&arr, 3);
  u8ArrMap(&arr, doubleIt);
  assertEq(arr.data[0], 2);
  assertEq(arr.data[1], 4);
  assertEq(arr.data[2], 6);
  u8ArrFree(&arr);
}

test(array_sort) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 3);
  u8ArrPush(&arr, 1);
  u8ArrPush(&arr, 2);
  u8ArrSort(&arr);
  assertEq(arr.data[0], 1);
  assertEq(arr.data[1], 2);
  assertEq(arr.data[2], 3);
  u8ArrFree(&arr);
}

test(array_copy) {
  u8Arr_t a = u8ArrNew(NULL, 0);
  u8ArrPush(&a, 1);
  u8ArrPush(&a, 2);
  u8ArrPush(&a, 3);
  u8Arr_t b = u8ArrCopy(a);
  assertEq(b.length, a.length);
  assertEq(b.data[0], 1);
  assertEq(b.data[1], 2);
  assertEq(b.data[2], 3);
  u8ArrFree(&a);
  u8ArrFree(&b);
}

test(array_assign) {
  u8 data[] = {10, 20, 30};
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrAssign(&arr, data, 3);
  assertEq(arr.length, (size_t)3);
  assertEq(arr.data[0], 10);
  assertEq(arr.data[1], 20);
  assertEq(arr.data[2], 30);
  u8ArrFree(&arr);
}

test(array_clear) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 1);
  u8ArrPush(&arr, 2);
  u8ArrClear(&arr);
  assertEq(arr.length, (size_t)0);
  u8ArrFree(&arr);
}

test(array_new_with_data) {
  u8 data[] = {5, 10, 15};
  u8Arr_t arr = u8ArrNew(data, 3);
  assertEq(arr.length, (size_t)3);
  assertEq(arr.data[0], 5);
  assertEq(arr.data[1], 10);
  assertEq(arr.data[2], 15);
  u8ArrFree(&arr);
}

test(array_int_types) {
  i32Arr_t arr = i32ArrNew(NULL, 0);
  i32ArrPush(&arr, -10);
  i32ArrPush(&arr, 0);
  i32ArrPush(&arr, 10);
  assertEq(arr.length, (size_t)3);
  assertEq(i32ArrGet(&arr, 0), -10);
  assertEq(i32ArrGet(&arr, 2), 10);
  i32ArrFree(&arr);
}

test(array_float_types) {
  f64Arr_t arr = f64ArrNew(NULL, 0);
  f64ArrPush(&arr, 3.14);
  f64ArrPush(&arr, 2.71);
  assertEq(arr.length, (size_t)2);
  f64ArrFree(&arr);
}

test(array_char_type) {
  cArr_t arr = cArrNew(NULL, 0);
  cArrPush(&arr, 'a');
  cArrPush(&arr, 'b');
  cArrPush(&arr, 'c');
  assertEq(arr.length, (size_t)3);
  assertEq(cArrGet(&arr, 0), 'a');
  assertEq(cArrGet(&arr, 2), 'c');
  cArrFree(&arr);
}

test(array_pop_empty) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  assertEq(u8ArrPop(&arr), 0);
  assertEq(arr.length, (size_t)0);
  u8ArrFree(&arr);
}

test(array_insert_end_and_remove_last) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  u8ArrPush(&arr, 1);
  u8ArrInsert(&arr, 1, 2); // index == length → append
  assertEq(arr.length, (size_t)2);
  assertEq(arr.data[1], 2);
  u8ArrRemove(&arr, 1); // remove last
  assertEq(arr.length, (size_t)1);
  assertEq(arr.data[0], 1);
  u8ArrFree(&arr);
}

test(array_growth) {
  u8Arr_t arr = u8ArrNew(NULL, 0);
  for (int i = 0; i < 100; i++)
    u8ArrPush(&arr, (u8)i);
  assertEq(arr.length, (size_t)100);
  assertTrue(arr.capacity >= 100);
  assertEq(arr.data[99], 99);
  u8ArrFree(&arr);
}

int main() {
  runTest(array_new_free);
  runTest(array_push_pop);
  runTest(array_get_set);
  runTest(array_insert_remove);
  runTest(array_contains_find);
  runTest(array_reverse);
  runTest(array_fill);
  runTest(array_map);
  runTest(array_sort);
  runTest(array_copy);
  runTest(array_assign);
  runTest(array_clear);
  runTest(array_new_with_data);
  runTest(array_int_types);
  runTest(array_float_types);
  runTest(array_char_type);
  runTest(array_pop_empty);
  runTest(array_insert_end_and_remove_last);
  runTest(array_growth);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
