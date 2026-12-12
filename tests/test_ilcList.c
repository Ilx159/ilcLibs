#include "ilcTest.h"
#include "ilcTypes.h"

typedef struct {
  int x;
  int y;
} pair_t;

#define XLIST_TYPES X(i32, int) X(f64, double) X(pair, pair_t)
#include "ilcList.h"

test(list_push_front_is_lifo) {
  i32List_t l;
  i32CreateList(&l);
  assertTrue(i32EmptyList(&l));
  i32PushList(&l, 10);
  i32PushList(&l, 20);
  i32PushList(&l, 30);
  assertTrue(!i32EmptyList(&l));
  assertEq(l.length, 3);
  // push front: the last pushed value sits at position 0
  assertEq(i32GetList(&l, 0), 30);
  assertEq(i32GetList(&l, 1), 20);
  assertEq(i32GetList(&l, 2), 10);
  i32FreeList(&l);
}

test(list_append_is_fifo) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 1);
  i32AppendList(&l, 2);
  i32AppendList(&l, 3);
  assertEq(l.length, 3);
  assertEq(i32GetList(&l, 0), 1);
  assertEq(i32GetList(&l, 1), 2);
  assertEq(i32GetList(&l, 2), 3);
  i32FreeList(&l);
}

test(list_append_to_empty_becomes_head) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 42);
  assertTrue(!i32EmptyList(&l));
  assertEq(i32GetList(&l, 0), 42);
  i32FreeList(&l);
}

test(list_insert_after) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 1);
  i32AppendList(&l, 3);
  i32InsertAfterList(&l, 0, 2); // 1, 2, 3
  assertEq(l.length, 3);
  assertEq(i32GetList(&l, 0), 1);
  assertEq(i32GetList(&l, 1), 2);
  assertEq(i32GetList(&l, 2), 3);
  i32InsertAfterList(&l, 2, 4); // insert after the last node
  assertEq(l.length, 4);
  assertEq(i32GetList(&l, 3), 4);
  i32InsertAfterList(&l, 99, 5); // invalid position: rejected, no crash
  assertEq(l.length, 4);
  i32FreeList(&l);
}

test(list_delete_by_value) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 1);
  i32AppendList(&l, 2);
  i32AppendList(&l, 3);
  i32DeleteList(&l, 2); // in the middle
  assertEq(l.length, 2);
  assertEq(i32GetList(&l, 0), 1);
  assertEq(i32GetList(&l, 1), 3);
  i32DeleteList(&l, 1); // the head
  assertEq(l.length, 1);
  assertEq(i32GetList(&l, 0), 3);
  i32DeleteList(&l, 99); // absent value: list untouched
  assertEq(l.length, 1);
  i32FreeList(&l);
}

test(list_delete_by_position) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 1);
  i32AppendList(&l, 2);
  i32AppendList(&l, 3);
  i32DeletePosList(&l, 1); // middle
  assertEq(l.length, 2);
  assertEq(i32GetList(&l, 0), 1);
  assertEq(i32GetList(&l, 1), 3);
  i32DeletePosList(&l, 0); // head
  assertEq(l.length, 1);
  assertEq(i32GetList(&l, 0), 3);
  i32DeletePosList(&l, 0); // last node
  assertTrue(i32EmptyList(&l));
  i32DeletePosList(&l, 0); // empty list: rejected, no crash
  i32FreeList(&l);
}

test(list_find) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 7);
  i32AppendList(&l, 8);
  i32AppendList(&l, 9);
  assertEq(i32FindList(&l, 9), 2);
  assertEq(i32FindList(&l, 7), 0);
  assertEq(i32FindList(&l, 100), -1); // not found
  i32FreeList(&l);
  assertEq(i32FindList(&l, 7), -1); // empty list
}

test(list_get_set) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 1);
  i32AppendList(&l, 2);
  i32SetList(&l, 1, 20);
  assertEq(i32GetList(&l, 1), 20);
  assertEq(i32GetList(&l, 0), 1); // neighbour untouched
  assertEq(l.length, 2);
  assertEq(i32GetList(&l, 9), 0); // invalid position: zeroed value
  i32FreeList(&l);
  assertEq(i32GetList(&l, 0), 0); // empty list: zeroed value
}

test(list_free_is_idempotent) {
  i32List_t l;
  i32CreateList(&l);
  i32AppendList(&l, 1);
  i32AppendList(&l, 2);
  i32FreeList(&l);
  assertNull(l.head);
  assertEq(l.length, 0);
  assertTrue(i32EmptyList(&l));
  i32FreeList(&l); // second free: no nodes, safe
  assertEq(l.length, 0);
}

test(list_multiple_types) {
  i32List_t li;
  f64List_t lf;
  pair_t p1 = {1, 2};
  pair_t p2 = {3, 4};
  pair_t got;
  i32CreateList(&li);
  f64CreateList(&lf);
  i32AppendList(&li, 7);
  f64AppendList(&lf, 2.71);
  assertEq(i32GetList(&li, 0), 7);
  double d = f64GetList(&lf, 0);
  assertTrue(d > 2.70 && d < 2.72);
  i32FreeList(&li);
  f64FreeList(&lf);

  // custom struct: values are compared byte-wise by memcmp
  pairList_t lp;
  pairCreateList(&lp);
  pairAppendList(&lp, p1);
  pairAppendList(&lp, p2);
  assertEq(lp.length, 2);
  assertEq(pairFindList(&lp, p2), 1);
  got = pairGetList(&lp, 1);
  assertEq(got.x, 3);
  assertEq(got.y, 4);
  pairDeleteList(&lp, p1);
  assertEq(lp.length, 1);
  pairFreeList(&lp);
}

int main() {
  runTest(list_push_front_is_lifo);
  runTest(list_append_is_fifo);
  runTest(list_append_to_empty_becomes_head);
  runTest(list_insert_after);
  runTest(list_delete_by_value);
  runTest(list_delete_by_position);
  runTest(list_find);
  runTest(list_get_set);
  runTest(list_free_is_idempotent);
  runTest(list_multiple_types);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
