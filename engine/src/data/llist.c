#include "llist.h"

LList* _llist_create(u64 stride) {
  LList* list = mallocate(sizeof(LList), MEMORY_TAG_LINKED_LIST);
  list->stride = stride;
  list->head = NULL_PTR;
  list->head = NULL_PTR;
  return list;
}

void _llist_destroy(LList* list) {

  if (!(list->head == NULL_PTR && list->tail == NULL_PTR)) {

    LLNode* node = list->head;
  
    for(;;) {
      if (node) {
	LLNode* next_node = node->next;
	llnode_destroy(node, list->stride);
      } else {
	break;
      }
    }
  }
  mfree(list, sizeof(LList), MEMORY_TAG_LINKED_LIST);
}

LLNode* llnode_create(void* val, u64 stride, LLNode* prev, LLNode* next) {
  LLNode* node = mallocate(sizeof(LLNode), MEMORY_TAG_LINKED_LIST);
  node->prev = prev;
  node->next = next;

  node->data = mallocate(stride, MEMORY_TAG_LINKED_LIST);
  mcopy_memory(node->data, val, stride);
  return node;
}

void llnode_destroy(LLNode* node, u64 stride) {
  mfree(node->data, stride, MEMORY_TAG_LINKED_LIST);
  node->data = NULL_PTR;
  node->next = NULL_PTR;
  node->prev = NULL_PTR;
  mfree(node, sizeof(LLNode), MEMORY_TAG_LINKED_LIST);
}
