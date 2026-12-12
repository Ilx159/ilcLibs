#ifndef ILCLIST_H
#define ILCLIST_H

#include "ilcTypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define the desired types before the include:
 *   #define XLIST_TYPES X(i32, int) X(person, Person)
 */

#ifndef XLIST_TYPES
#error "Define XLIST_TYPES, e.g.: #define XLIST_TYPES X(name, type)"
#endif

/* Each type becomes a singly linked list.
 * Every node is allocated with malloc and holds the value plus a pointer to
 * the next node; the list itself only stores the head pointer and the current
 * length. Nothing is allocated on create: nodes are born on insertions
 * (push/append/insertAfter) and die on delete/free.
 */
#define X(name, type)                                                          \
  typedef struct name##Node {                                                  \
    type data;               /* value stored in the node */                    \
    struct name##Node *next; /* next node, NULL at the tail */                 \
  } name##Node_t;                                                              \
  typedef struct {                                                             \
    name##Node_t *head; /* first node; NULL = empty list */                    \
    i64 length;         /* number of live nodes */                             \
  } name##List_t;
XLIST_TYPES
#undef X

#define X(name, type)                                                          \
  /* Creates an empty list: no node is allocated here, just head/length. */    \
  static inline void name##CreateList(name##List_t *l) {                       \
    l->head = NULL;                                                            \
    l->length = 0;                                                             \
  }                                                                            \
  /* Frees every node (clear the list) and resets it to empty.                 \
   * Saves the next pointer before free, otherwise the rest of the list        \
   * would be lost. Safe to call again on an empty list (free(NULL)). */       \
  static inline void name##FreeList(name##List_t *l) {                         \
    name##Node_t *current = l->head;                                           \
    while (current != NULL) {                                                  \
      name##Node_t *next = current->next;                                      \
      free(current);                                                           \
      current = next;                                                          \
    }                                                                          \
    l->head = NULL;                                                            \
    l->length = 0;                                                             \
  }                                                                            \
  /* Returns 1 when there is no node at all (head == NULL). */                 \
  static inline int name##EmptyList(name##List_t *l) {                         \
    return l->head == NULL;                                                    \
  }                                                                            \
  /* push front: inserts `data` at the head of the list, O(1).                 \
   * The new node points to the old head and becomes the head. */              \
  static inline void name##PushList(name##List_t *l, type data) {              \
    name##Node_t *newNode = (name##Node_t *)malloc(sizeof(name##Node_t));      \
    newNode->data = data;                                                      \
    newNode->next = l->head;                                                   \
    l->head = newNode;                                                         \
    l->length++;                                                               \
  }                                                                            \
  /* append: inserts `data` at the tail of the list, O(n), because it must     \
   * walk from the head to the last node (the one without a next).             \
   * On an empty list the new node becomes the head right away. */             \
  static inline void name##AppendList(name##List_t *l, type data) {            \
    name##Node_t *newNode = (name##Node_t *)malloc(sizeof(name##Node_t));      \
    newNode->data = data;                                                      \
    newNode->next = NULL;                                                      \
    if (l->head == NULL) {                                                     \
      l->head = newNode;                                                       \
      l->length = 1;                                                           \
      return;                                                                  \
    }                                                                          \
    name##Node_t *last = l->head;                                              \
    while (last->next != NULL)                                                 \
      last = last->next;                                                       \
    last->next = newNode;                                                      \
    l->length++;                                                               \
  }                                                                            \
  /* insert after: puts `data` right after the node at position `pos`, O(pos). \
   * `pos` must be a valid index (0 .. length-1). The new node is linked       \
   * between node `pos` and the node that used to follow it. */                \
  static inline void name##InsertAfterList(name##List_t *l, i64 pos,           \
                                           type data) {                        \
    if (pos < 0 || pos >= l->length) {                                         \
      fprintf(stderr, "\nError: Invalid position\n");                          \
      return;                                                                  \
    }                                                                          \
    name##Node_t *prev = l->head;                                              \
    for (i64 i = 0; i < pos; i++)                                              \
      prev = prev->next;                                                       \
    name##Node_t *newNode = (name##Node_t *)malloc(sizeof(name##Node_t));      \
    newNode->data = data;                                                      \
    newNode->next = prev->next;                                                \
    prev->next = newNode;                                                      \
    l->length++;                                                               \
  }                                                                            \
  /* delete by value: removes the first node whose data equals `data`, O(n).   \
   * The comparison is byte-wise (memcmp), so it also works for custom         \
   * structs, not only int/double.                                             \
   * If the target is the head, head becomes the second node; otherwise the    \
   * previous node relinks the list past the removed node before the free.     \
   * Value not found: the list stays untouched. */                             \
  static inline void name##DeleteList(name##List_t *l, type data) {            \
    name##Node_t *current = l->head;                                           \
    name##Node_t *prev = NULL;                                                 \
    while (current != NULL &&                                                  \
           memcmp(&current->data, &data, sizeof(type)) != 0) {                 \
      prev = current;                                                          \
      current = current->next;                                                 \
    }                                                                          \
    if (current == NULL) /* value not found */                                 \
      return;                                                                  \
    if (prev == NULL) /* the node to remove is the head */                     \
      l->head = current->next;                                                 \
    else                                                                       \
      prev->next = current->next;                                              \
    free(current);                                                             \
    l->length--;                                                               \
  }                                                                            \
  /* delete by position: removes the node at index `pos`, O(pos).              \
   * Walks to the previous node (pos-1) to relink the list around the node     \
   * that leaves; with pos == 0 the head simply becomes the second node. */    \
  static inline void name##DeletePosList(name##List_t *l, i64 pos) {           \
    if (l->head == NULL) {                                                     \
      fprintf(stderr, "\nError: List is empty\n");                             \
      return;                                                                  \
    }                                                                          \
    if (pos < 0 || pos >= l->length) {                                         \
      fprintf(stderr, "\nError: Invalid position\n");                          \
      return;                                                                  \
    }                                                                          \
    name##Node_t *toRemove;                                                    \
    if (pos == 0) { /* remove the head */                                      \
      toRemove = l->head;                                                      \
      l->head = toRemove->next;                                                \
    } else {                                                                   \
      name##Node_t *prev = l->head;                                            \
      for (i64 i = 0; i < pos - 1; i++)                                        \
        prev = prev->next;                                                     \
      toRemove = prev->next;                                                   \
      prev->next = toRemove->next;                                             \
    }                                                                          \
    free(toRemove);                                                            \
    l->length--;                                                               \
  }                                                                            \
  /* find: returns the 0-based position of the first node with `data`.         \
   * Empty list or value not found: prints the error and returns -1. */        \
  static inline i64 name##FindList(name##List_t *l, type data) {               \
    if (l->head == NULL) {                                                     \
      fprintf(stderr, "\nError: List is empty\n");                             \
      return -1;                                                               \
    }                                                                          \
    i64 pos = 0;                                                               \
    name##Node_t *current = l->head;                                           \
    while (current != NULL &&                                                  \
           memcmp(&current->data, &data, sizeof(type)) != 0) {                 \
      current = current->next;                                                 \
      pos++;                                                                   \
    }                                                                          \
    if (current == NULL) {                                                     \
      fprintf(stderr, "\nError: Value not found\n");                           \
      return -1;                                                               \
    }                                                                          \
    return pos;                                                                \
  }                                                                            \
  /* get: returns the value at position `pos`, O(pos).                         \
   * On error (empty list or out of range) it prints to stderr and returns     \
   * a zeroed `type`, the same as Pop/Peek do in ilcStack/ilcQueue.            \
   * The list is left unchanged. */                                            \
  static inline type name##GetList(name##List_t *l, i64 pos) {                 \
    type tmp;                                                                  \
    memset(&tmp, 0, sizeof(type));                                             \
    if (l->head == NULL) {                                                     \
      fprintf(stderr, "\nError: List is empty\n");                             \
      return tmp;                                                              \
    }                                                                          \
    if (pos < 0 || pos >= l->length) {                                         \
      fprintf(stderr, "\nError: Invalid position\n");                          \
      return tmp;                                                              \
    }                                                                          \
    name##Node_t *current = l->head;                                           \
    for (i64 i = 0; i < pos; i++)                                              \
      current = current->next;                                                 \
    return current->data;                                                      \
  }                                                                            \
  /* set: overwrites the value of the node at position `pos`, O(pos).          \
   * Only the value changes: next pointers and length stay the same. */        \
  static inline void name##SetList(name##List_t *l, i64 pos, type data) {      \
    if (l->head == NULL) {                                                     \
      fprintf(stderr, "\nError: List is empty\n");                             \
      return;                                                                  \
    }                                                                          \
    if (pos < 0 || pos >= l->length) {                                         \
      fprintf(stderr, "\nError: Invalid position\n");                          \
      return;                                                                  \
    }                                                                          \
    name##Node_t *current = l->head;                                           \
    for (i64 i = 0; i < pos; i++)                                              \
      current = current->next;                                                 \
    current->data = data;                                                      \
  }
XLIST_TYPES
#undef X

#endif /* ILCLIST_H */
