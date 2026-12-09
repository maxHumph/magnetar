/**
 * @file llist.h
 */

#pragma once

#include "define.h"
#include "core/mg_memory.h"

typedef struct LLNode {
  struct LLNode* prev;
  struct LLNode* next;
  void* data;
} LLNode;

typedef struct LList {
  u64 stride;
  
  LLNode* head;
  LLNode* tail;
} LList;

MGAPI LList* _llist_create(u64 stride);

MGAPI void _llist_destroy(LList* list);

MGAPI void _llist_insert(LList* list, u64 index, void* val);
MGAPI void _llist_push_head(LList* list, void* val);
MGAPI void _llist_push_tail(LList* list, void* val);

MGAPI void* _llist_pop_at(LList* list, u64 index);
MGAPI void* _llist_pop_head(LList* list);
MGAPI void* _llist_pop_tail(LList* list);

#define llist_create(type) _llist_create(sizeof(type))

#define llist_destroy(list) _llist_destroy(llist)

#define llist_insert(list, index, val) \
  {					\
    __typeof__(val) temp = val;		\
    _llist_insert(list, index, temp);	\
  }					

#define llist_push_head(list, val) \
  {				    \
    __typeof__(val) temp = val;	    \
    _llist_push_head(list, temp);  \
  }

#define llist_push_tail(list, val)		\
  {						\
    __typeof__(val) temp = val;			\
    _llist_push_tail(list, temp);		\
  }

#define llist_pop_at(list, index) _llist_pop_at(llist, index)

#define llist_pop_head(list) _llist_pop_head(llist)

#define llist_pop_tail(list) _llist_pop_tail(llist)

LLNode* llnode_create(void* val, u64 stride, LLNode* prev, LLNode* next);

void llnode_destroy(LLNode* node, u64 stride);
