/* External includes */
#include "stdlib.h"
#include "stdio.h"
/* Own includes */
#include "linked_list.h"



node_ptr_t ll_createNode(void)
{
  /* Dinamically allocate a memory block
  for a node */
  return (node_ptr_t)(malloc( sizeof( node_t ) ));
}

void ll_initializeNode(node_ptr_t node, char charac, uint8 row, uint8 column, snakeSegmDir_t segDir)
{
  node->character    = charac;
  node->segmCurrentCoord.row = row;
  node->segmCurrentCoord.column = column;
  node->segmPrevCoord.row = row;
  node->segmPrevCoord.column = column;
  node->snakeCurrSegmDir = segDir;
  node->snakePrevSegmDir = segDir;
  node->nxt_node_ptr = NULL;
}

node_ptr_t ll_createLinkedList(char charac, uint8 x, uint8 y, snakeSegmDir_t segDir)
{
  /* Allocate a memory block for the
  head node */
  node_ptr_t ll_head = ll_createNode();
  /* Set the members of the node to default
  values */
  ll_initializeNode(ll_head, charac, x, y, segDir);
  
  return ll_head;
}

void ll_destroyLinkedList(node_ptr_t linkedListHead)
{
  node_ptr_t tmpNode;
  
  if( NULL != linkedListHead )
  {
    tmpNode = linkedListHead;
    /* Iterate over the linked list untill we get
    to the last node of the list (node that points
    to NULL) */
    while( NULL != linkedListHead->nxt_node_ptr )
    {
      /* Update head to point to the next node of
      the list */
      linkedListHead = linkedListHead->nxt_node_ptr;
      /* free previous head node */
      free(tmpNode);
      /* Update tmpNode to the new head node of the
      linked list */
      tmpNode = linkedListHead;
    }
  
    /* When we get here means that tmpNode = linkedListHead, and
     linkedListHead->nxt_node_ptr = NULL, than is just a metter
     of free this last node and the whole list will be deallocated */
     free(linkedListHead);
  }
  else
  {
    /* If linkedListHead points to NULL instead of a 
    node, than there is no linked list to be deallocated */
  }  
}

void ll_printLinkedList(const node_t * linkedListHead)
{
  node_ptr_t tmpNode;
  
  if( NULL != linkedListHead )
  {
    tmpNode = linkedListHead;
    /* Iterate over the linked list untill we get
    to the last node of the list (node that points
    to NULL) */
    while( NULL != tmpNode->nxt_node_ptr )
    {
      printf( "%d\n", tmpNode->character );
      tmpNode = tmpNode->nxt_node_ptr;
    }
  
    /* When we get here means that 
    tmpNode-> nxt_node_ptr = NULL */
    printf( "%d\n", tmpNode->character );
  }
  else
  {
    /* If linkedListHead points to NULL instead of a 
    node, than there is no linked list to be printed */
  }

}


