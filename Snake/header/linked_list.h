#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "types.h"
#include "Snake_Game.h"

typedef struct node_st
{
  char character;
  snakeCoord_t segmCurrentCoord;
  snakeCoord_t segmPrevCoord;
  snakeSegmDir_t snakeCurrSegmDir;
  snakeSegmDir_t snakePrevSegmDir;
  struct node_st * nxt_node_ptr;
} node_t;

typedef node_t * node_ptr_t;

extern node_ptr_t ll_createNode(void);
extern void ll_initializeNode(node_ptr_t, char, uint8, uint8, snakeSegmDir_t);
extern node_ptr_t ll_createLinkedList(char, uint8, uint8, snakeSegmDir_t);
extern void ll_destroyLinkedList(node_ptr_t);
extern void ll_insertNode(node_t *);
extern void ll_getLastNode(node_t *);
extern void ll_removeLastNode(node_t *);
extern void ll_printLinkedList(const node_t *);

#endif /* end of LINKED_LIST_H */
