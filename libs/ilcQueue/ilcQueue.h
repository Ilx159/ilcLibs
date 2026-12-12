#ifndef ILCQUEUE_H
#define ILCQUEUE_H

#include "ilcTypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define the desired types before the include:
 *   #define XQUEUE_TYPES X(i32, int) X(person, Person)
 */

#ifndef XQUEUE_TYPES
#error "Define XQUEUE_TYPES, e.g.: #define XQUEUE_TYPES X(name, type)"
#endif

#define X(name, type)                                                          \
  typedef struct {                                                             \
    type *data;                                                                \
    size_t front;                                                              \
    size_t rear;                                                               \
    size_t length;                                                             \
    size_t size;                                                               \
  } name##Queue_t;
XQUEUE_TYPES
#undef X

#define X(name, type)                                                          \
  static inline void name##CreateQueue(name##Queue_t *q, size_t size) {        \
    q->front = 0;                                                              \
    q->rear = 0;                                                               \
    q->length = 0;                                                             \
    q->size = size;                                                            \
    q->data =                                                                  \
        malloc(sizeof(type) * size); /*verify data after creating queue*/      \
  }                                                                            \
  static inline void name##FreeQueue(name##Queue_t *q) {                       \
    free(q->data);                                                             \
    q->data = NULL;                                                            \
    q->front = 0;                                                              \
    q->rear = 0;                                                               \
    q->length = 0;                                                             \
    q->size = 0;                                                               \
  }                                                                            \
  static inline int name##FullQueue(name##Queue_t *q) {                        \
    if (q->length == q->size)                                                  \
      return 1;                                                                \
    else                                                                       \
      return 0;                                                                \
  }                                                                            \
  static inline int name##EmptyQueue(name##Queue_t *q) {                       \
    if (q->length == 0)                                                        \
      return 1;                                                                \
    else                                                                       \
      return 0;                                                                \
  }                                                                            \
  static inline void name##Enqueue(name##Queue_t *q, type data) {              \
    if (name##FullQueue(q)) {                                                  \
      fprintf(stderr, "\nError: Queue is full\n");                             \
    } else {                                                                   \
      q->data[q->rear] = data;                                                 \
      q->rear = (q->rear + 1) % q->size;                                       \
      q->length++;                                                             \
    }                                                                          \
  }                                                                            \
  static inline type name##Dequeue(name##Queue_t *q) {                         \
    type tmp;                                                                  \
    memset(&tmp, 0, sizeof(type));                                             \
    if (name##EmptyQueue(q)) {                                                 \
      fprintf(stderr, "\nError: Queue is empty\n");                            \
    } else {                                                                   \
      tmp = q->data[q->front];                                                 \
      q->front = (q->front + 1) % q->size;                                     \
      q->length--;                                                             \
    }                                                                          \
    return tmp;                                                                \
  }                                                                            \
  static inline type name##PeekQueue(name##Queue_t *q) {                       \
    type tmp;                                                                  \
    memset(&tmp, 0, sizeof(type));                                             \
    if (!name##EmptyQueue(q)) {                                                \
      tmp = q->data[q->front];                                                 \
    }                                                                          \
    return tmp;                                                                \
  }
XQUEUE_TYPES
#undef X

#endif /* ILCQUEUE_H */
