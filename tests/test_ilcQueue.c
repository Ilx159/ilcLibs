#include "ilcTest.h"
#include "ilcTypes.h"
#define XQUEUE_TYPES X(i32, int) X(f64, double)
#include "ilcQueue.h"

test(queue_fifo) {
  i32Queue_t q;
  i32CreateQueue(&q, 3);
  assertTrue(i32EmptyQueue(&q));
  i32Enqueue(&q, 1);
  i32Enqueue(&q, 2);
  i32Enqueue(&q, 3);
  assertTrue(i32FullQueue(&q));
  assertEq(i32Dequeue(&q), 1);
  assertEq(i32Dequeue(&q), 2);
  assertEq(i32Dequeue(&q), 3);
  assertTrue(i32EmptyQueue(&q));
  i32FreeQueue(&q);
}

test(queue_wraparound) {
  i32Queue_t q;
  i32CreateQueue(&q, 2);
  i32Enqueue(&q, 10);
  i32Enqueue(&q, 20);
  assertEq(i32Dequeue(&q), 10); // rear wraps with the next enqueue
  i32Enqueue(&q, 30);
  assertEq(i32Dequeue(&q), 20);
  assertEq(i32Dequeue(&q), 30);
  assertTrue(i32EmptyQueue(&q));
  i32FreeQueue(&q);
}

test(queue_full_drops_enqueue) {
  i32Queue_t q;
  i32CreateQueue(&q, 2);
  i32Enqueue(&q, 1);
  i32Enqueue(&q, 2);
  assertTrue(i32FullQueue(&q));
  i32Enqueue(&q, 3); // dropped, queue already full
  assertEq(i32Dequeue(&q), 1);
  assertEq(i32Dequeue(&q), 2);
  assertTrue(i32EmptyQueue(&q));
  i32FreeQueue(&q);
}

test(queue_peek_does_not_remove) {
  i32Queue_t q;
  i32CreateQueue(&q, 2);
  i32Enqueue(&q, 5);
  assertEq(i32PeekQueue(&q), 5);
  assertEq(i32PeekQueue(&q), 5); // still there
  assertEq(q.length, (size_t)1);
  assertEq(i32Dequeue(&q), 5);
  i32FreeQueue(&q);
}

test(queue_empty_ops_return_zero) {
  i32Queue_t q;
  i32CreateQueue(&q, 2);
  assertEq(i32Dequeue(&q), 0);
  assertEq(i32PeekQueue(&q), 0);
  i32FreeQueue(&q);
}

test(queue_size_zero_always_full) {
  i32Queue_t q;
  i32CreateQueue(&q, 0);
  assertTrue(i32FullQueue(&q));
  assertTrue(i32EmptyQueue(&q));
  i32Enqueue(&q, 1); // rejected, no crash
  assertEq(i32Dequeue(&q), 0);
  i32FreeQueue(&q);
}

test(queue_free_is_idempotent) {
  i32Queue_t q;
  i32CreateQueue(&q, 2);
  i32Enqueue(&q, 1);
  i32FreeQueue(&q);
  assertNull(q.data);
  i32FreeQueue(&q); // second free: free(NULL), safe
  assertEq(q.length, (size_t)0);
}

test(queue_multiple_types) {
  i32Queue_t qi;
  f64Queue_t qf;
  i32CreateQueue(&qi, 2);
  f64CreateQueue(&qf, 2);
  i32Enqueue(&qi, 7);
  f64Enqueue(&qf, 2.71);
  assertEq(i32Dequeue(&qi), 7);
  double d = f64PeekQueue(&qf);
  assertTrue(d > 2.70 && d < 2.72);
  i32FreeQueue(&qi);
  f64FreeQueue(&qf);
}

int main() {
  runTest(queue_fifo);
  runTest(queue_wraparound);
  runTest(queue_full_drops_enqueue);
  runTest(queue_peek_does_not_remove);
  runTest(queue_empty_ops_return_zero);
  runTest(queue_size_zero_always_full);
  runTest(queue_free_is_idempotent);
  runTest(queue_multiple_types);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
