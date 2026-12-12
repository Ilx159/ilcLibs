#ifndef ILCSTACK_H
#define ILCSTACK_H

#include "ilcTypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define the desired types before the include:
 *   #define XSTACK_TYPES X(person, Person) X(i32, int)
 */

#ifndef XSTACK_TYPES
#error "Define XSTACK_TYPES, e.g.: #define XSTACK_TYPES X(name, type)"
#endif

#define X(name, type)                                                          \
  typedef struct {                                                             \
    type *data;                                                                \
    i64 top;                                                                   \
    i64 size;                                                                  \
  } name##Stack_t;
XSTACK_TYPES
#undef X

#define X(name, type)                                                          \
  static inline void name##CreateStack(name##Stack_t *s, size_t size) {        \
    s->top = -1;                                                               \
    s->data =                                                                  \
        malloc(sizeof(type) * size); /*verify data after creating stack*/      \
    s->size = size;                                                            \
  }                                                                            \
  static inline void name##FreeStack(name##Stack_t *s) {                       \
    s->top = -1;                                                               \
    free(s->data);                                                             \
    s->size = 0;                                                               \
  }                                                                            \
  static inline int name##FullStack(name##Stack_t *s) {                        \
    if (s->top == s->size - 1)                                                 \
      return 1;                                                                \
    else                                                                       \
      return 0;                                                                \
  }                                                                            \
  static inline int name##EmptyStack(name##Stack_t *s) {                       \
    if (s->top == -1)                                                          \
      return 1;                                                                \
    else                                                                       \
      return 0;                                                                \
  }                                                                            \
  static inline void name##PushStack(name##Stack_t *s, type data) {            \
    if (name##FullStack(s))                                                    \
      fprintf(stderr, "\nError: Stack is full\n");                             \
    else {                                                                     \
      s->top++;                                                                \
      s->data[s->top] = data;                                                  \
    }                                                                          \
  }                                                                            \
  static inline type name##PopStack(name##Stack_t *s) {                        \
    type tmp;                                                                  \
    memset(&tmp, 0, sizeof(type));                                             \
    if (name##EmptyStack(s))                                                   \
      fprintf(stderr, "\nError: Stack is empty\n");                            \
    else {                                                                     \
      tmp = s->data[s->top];                                                   \
      s->top--;                                                                \
    }                                                                          \
    return tmp;                                                                \
  }
XSTACK_TYPES
#undef X

#endif /* ILCSTACK_H */
