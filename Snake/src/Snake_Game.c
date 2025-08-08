/*
 ===============================================================================
 Name        : Snake_Game.c
 Author      : Guilherme Terrell
 Version     :
 Copyright   : Your copyright notice
 Description : Snake game in C, Ansi-style
 ===============================================================================
 */

/* External includes */
#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"
#include "Snake_userInterface.h"
/* Own includes */
#include "Snake_Game.h"

#define SCREEN_HEIGHT   (uint8)(40U)
#define SCREEN_WIDTH    (uint8)(120U)


static char screenBuffer[SCREEN_HEIGHT][SCREEN_WIDTH];
static node_ptr_t Snake = NULL;
static foodCoord_t foodCoord = {SCREEN_WIDTH, SCREEN_HEIGHT};
boolean snakeColisionDetected = FALSE;
boolean updateFoodPosition = TRUE;


static void Snake_Game_printSnake(const node_t *);
static void Snake_Game_updateSnakePosition(node_t *);
static void Snake_Game_snakeEatFood(node_t *, foodCoord_t);
static void Snake_Game_colisonDetection(node_t *);
static void Snake_Game_screenEdgesColision(node_t *);
static void Snake_Game_bodySegmentsColision(node_t *);
static void Snake_Game_printDeadSnake(node_ptr_t);
static void Snake_Game_updateFoodPosition(const node_t *, foodCoord_t *);
static void Snake_Game_printFood(foodCoord_t);
static void Snake_Game_updateSnakeDirection(node_t *, char);
static void Snake_Game_updateSnakeHeadChar(node_t *);
static void Snake_Game_updateSnakeSegments( node_ptr_t );


void Snake_Game_resetBoard(void)
{
  uint8 width, height;

  /* Clear all the screen and move the cursor to
   * it home position */
  system("clear");

  for( height = 0U; height < SCREEN_HEIGHT; height++ )
  {
    for( width = 0U; width < SCREEN_WIDTH; width++)
    {
      if( (0U == height) || ((SCREEN_HEIGHT - 1U) == height) )
      {
        screenBuffer[height][width] = '#';
      }
      else if( (0U < height) && ((0U == width) || ((SCREEN_WIDTH - 1U) == width)) )
      {
        screenBuffer[height][width] = '#';
      }
      else
      {
        screenBuffer[height][width] = ' ';
      }
    }
  }
}



void Snake_Game_printBoard(void)
{
  uint8 width, height;

  for( height = 0U; height < SCREEN_HEIGHT; height++ )
  {
    for( width = 0U; width < SCREEN_WIDTH; width++)
    {
      printf("%c", screenBuffer[height][width]);
    }
    printf("\n");
  }
}

void Snake_Game_initSnake(void)
{
  uint8 row = (SCREEN_HEIGHT / 2U);
  uint8 column = (SCREEN_WIDTH / 2U);
  snakeSegmDir_t segDir = SNAKE_HEAD_DIR_LEFT;

  Snake = ll_createLinkedList('<', row, column, segDir);
}

static void Snake_Game_printSnake(const node_t * snakeHead)
{
  node_ptr_t tmpNode;
  snakeCoord_t segCoord;

  if( NULL != snakeHead )
  {
    for(tmpNode = snakeHead; tmpNode != NULL; tmpNode = tmpNode->nxt_node_ptr)
    {
      /* Get current segment position */
      segCoord.row = tmpNode->segmCurrentCoord.row;
      segCoord.column = tmpNode->segmCurrentCoord.column;
      /* Put the segment into the screen buffer */
      screenBuffer[segCoord.row][segCoord.column] = tmpNode->character;
    }
  }
  else
  {
    /* If linkedListHead points to NULL instead of a
    node, than there is no linked list to be printed */
  }
}

static void Snake_Game_updateSnakePosition(node_t * snakeHead)
{
  snakeCoord_t nextSegmCoord;
  snakeSegmDir_t nextSegmDir;
  node_ptr_t tmpNode = snakeHead;

  if( NULL != snakeHead )
  {
    tmpNode->segmPrevCoord.row = tmpNode->segmCurrentCoord.row;
    tmpNode->segmPrevCoord.column = tmpNode->segmCurrentCoord.column;
    tmpNode->snakePrevSegmDir = tmpNode->snakeCurrSegmDir;
    switch( snakeHead->snakeCurrSegmDir )
    {
      case SNAKE_HEAD_DIR_LEFT:
        snakeHead->segmCurrentCoord.column--;
      break;

      case SNAKE_HEAD_DIR_RIGHT:
       snakeHead->segmCurrentCoord.column++;
      break;

      case SNAKE_HEAD_DIR_UP:
        snakeHead->segmCurrentCoord.row--;
      break;

      case SNAKE_HEAD_DIR_DOWN:
        snakeHead->segmCurrentCoord.row++;
      break;

      default:
      break;
    }

    Snake_Game_updateSnakeSegments(snakeHead);
  }
  else
  {
    /* If linkedListHead points to NULL instead of a
    node, than there is no linked list to be printed */
  }
}

static void Snake_Game_snakeEatFood(node_t * snakeHead, foodCoord_t foodCoord)
{
  node_ptr_t tmpNode = NULL;

  if( NULL != snakeHead )
  {
    if( ( snakeHead->segmCurrentCoord.row    == foodCoord.row ) &&
        ( snakeHead->segmCurrentCoord.column == foodCoord.column ) )
    {
      updateFoodPosition = TRUE;
      for( tmpNode = snakeHead; tmpNode != NULL; tmpNode = tmpNode->nxt_node_ptr )
      {
        /* if NULL == tmpNode->nxt_node_ptr, than this is the last node of the linked list, and
         * its here where we need to insert the new node */
        if( NULL == tmpNode->nxt_node_ptr )
        {
          /* point next node pointer to the newly created node */
          tmpNode->nxt_node_ptr = ll_createNode();
          /* Initialized this new node */
          ll_initializeNode(tmpNode->nxt_node_ptr, 'o', tmpNode->segmPrevCoord.row, tmpNode->segmPrevCoord.column, tmpNode->snakePrevSegmDir);
          /* break out of the loop */
          break;
        }
        else
        {
          /* Do noting and keep iterating */
        }
      }
    }
    else
    {
      updateFoodPosition = FALSE;
    }
  }
  else
  {
    /* If linkedListHead points to NULL instead of a
    node, than there is no linked list to be printed */
  }
}


static void Snake_Game_updateSnakeDirection(node_t * snakeHead, char charac)
{
  snakeSegmDir_t userInputSegmDir = SNAKE_HEAD_DIR_MAXNUM;

  if( NULL != snakeHead )
  {
    /* save current position */
    snakeHead->segmPrevCoord.row = snakeHead->segmCurrentCoord.row;
    snakeHead->segmPrevCoord.column = snakeHead->segmCurrentCoord.column;
    snakeHead->snakePrevSegmDir = snakeHead->snakeCurrSegmDir;
    switch(charac)
    {
      case 'w':
        userInputSegmDir = SNAKE_HEAD_DIR_UP;
      break;

      case 's':
        userInputSegmDir = SNAKE_HEAD_DIR_DOWN;
      break;

      case 'a':
        userInputSegmDir = SNAKE_HEAD_DIR_LEFT;
      break;

      case 'd':
        userInputSegmDir = SNAKE_HEAD_DIR_RIGHT;
      break;

      default:
        /* By default, keep on the same direction */
        userInputSegmDir = snakeHead->snakeCurrSegmDir;
      break;
    }

    /* Direction has changed */
    if( ( userInputSegmDir != snakeHead->snakeCurrSegmDir ) &&
        ( 0U == ( userInputSegmDir & snakeHead->snakeCurrSegmDir ) ) )
    {
      snakeHead->snakePrevSegmDir = snakeHead->snakeCurrSegmDir;
      snakeHead->snakeCurrSegmDir = userInputSegmDir;
      Snake_Game_updateSnakeHeadChar( snakeHead );
    }
    else
    {
      /* Do nothing */
    }
  }
  else
  {
    /* If linkedListHead points to NULL instead of a
    node, than there is no linked list to be printed */
  }
}

static void Snake_Game_updateSnakeHeadChar(node_t * snakeHead)
{
  if( NULL != snakeHead )
  {
    switch(snakeHead->snakeCurrSegmDir)
    {
      case SNAKE_HEAD_DIR_UP:
        snakeHead->character = '^';
      break;

      case SNAKE_HEAD_DIR_DOWN:
        snakeHead->character = 'v';
      break;

      case SNAKE_HEAD_DIR_LEFT:
        snakeHead->character = '<';
      break;

      case SNAKE_HEAD_DIR_RIGHT:
        snakeHead->character = '>';
      break;

      default:
        /* Do nothing */
      break;
    }
  }
  else
  {
    /* If linkedListHead points to NULL instead of a
    node, than there is no linked list to be printed */
  }
}

static void Snake_Game_colisonDetection(node_t * snakeHead)
{
  Snake_Game_screenEdgesColision(snakeHead);
  Snake_Game_bodySegmentsColision(snakeHead);
  if( TRUE == snakeColisionDetected )
  {
    /* print dead snake */
    Snake_Game_printDeadSnake(snakeHead);
    /* destroy snake */
    ll_destroyLinkedList(snakeHead);
  }
}

static void Snake_Game_printDeadSnake(node_ptr_t snakeHead)
{
  node_ptr_t tmpNode = NULL;

  if( NULL != snakeHead )
  {
    for( tmpNode = snakeHead->nxt_node_ptr; tmpNode != NULL; tmpNode = tmpNode->nxt_node_ptr )
    {
      screenBuffer[tmpNode->segmCurrentCoord.row][tmpNode->segmCurrentCoord.column] = 'x';
    }
    /* Keep the snake head char */
    screenBuffer[snakeHead->segmCurrentCoord.row][snakeHead->segmCurrentCoord.column] = snakeHead->character;
  }
  else
  {
    /* Do nothing */
  }
}

static void Snake_Game_screenEdgesColision(node_t * snakeHead)
{
  if( ( 0U == snakeHead->segmCurrentCoord.row                     ) ||
      ( (SCREEN_HEIGHT - 1U) == snakeHead->segmCurrentCoord.row   ) ||
	  ( 0U == snakeHead->segmCurrentCoord.column                  ) ||
	  ( (SCREEN_WIDTH - 1U) == snakeHead->segmCurrentCoord.column ) )
  {
    snakeColisionDetected = TRUE;
  }
  else
  {
    snakeColisionDetected = FALSE;
  }
}

static void Snake_Game_bodySegmentsColision(node_ptr_t snakeHead)
{
  node_ptr_t tmpNode = NULL;

  if( NULL != snakeHead )
  {
    for( tmpNode = snakeHead->nxt_node_ptr; tmpNode != NULL; tmpNode = tmpNode->nxt_node_ptr )
    {
      if( ( tmpNode->segmCurrentCoord.row == snakeHead->segmCurrentCoord.row       ) &&
          ( tmpNode->segmCurrentCoord.column == snakeHead->segmCurrentCoord.column ) )
      {
        snakeColisionDetected = TRUE;
        break;
      }
      else
      {
        /* Do nothing */
      }
    }
  }
  else
  {
    /* Do noting since there is no snake */
  }
}

static void Snake_Game_updateFoodPosition(const node_t * snakeHead, foodCoord_t * foodCoord)
{
  uint8 row    = SCREEN_HEIGHT;
  uint8 column = SCREEN_WIDTH;
  boolean invalidFoodPosition = TRUE;
  node_t * tmp = NULL;

  if( ( NULL != snakeHead ) && ( TRUE == updateFoodPosition ) )
  {
    do
    {
      /* Generate random number for row */
      row    = (uint8)((rand() % (SCREEN_HEIGHT - 2U)) + 1U );
      /* Generate random number for column */
      column = (uint8)((rand() % (SCREEN_WIDTH - 2U)) + 1U );

      /* Iterate over the snake body to see if the food coordinates
       * matches with any segment of the snake body (including the head).
       * If thats the case, than the food coordinate is invalid
       * and must be generated again */
      for( tmp = snakeHead; tmp != NULL; tmp = tmp->nxt_node_ptr )
      {

        /* food coordinate matches with at least one of
         * the snake body segments, than its an invalid
         * position to place the food */
        if( ( row    == tmp->segmCurrentCoord.row    ) &&
            ( column == tmp->segmCurrentCoord.column ) )
        {
          /* set invalid position flag to true */
          invalidFoodPosition = TRUE;
          /* break out of the for loop. Since  invalidFoodPosition = TRUE,
           * the random number generation will be done again */
          break;
        }
        /* Food position does not match the current segment */
        else
        {
          /* Set flag to false but keep iterating until
           * all snake segments has been covered */
          invalidFoodPosition = FALSE;
        }
      }

    } while( TRUE == invalidFoodPosition );

    /* If we get here, than finally we've found
     * a valid place to put the food on the board */
    foodCoord->row = row;
    foodCoord->column = column;
    /* reset flag */
    updateFoodPosition = FALSE;
  }

  else /* NULL == snakeHead */
  {
    /* Invalid snake head pointer */
  }
}

static void Snake_Game_printFood(foodCoord_t foodCoord)
{
  screenBuffer[foodCoord.row][foodCoord.column] = '@';
}

/* Call this function after updating the following elements:
   - Snake head prev position
   - Snake head prev direction
   - Snake head current position
   - Snake head current direction
  When a user inputs a direction, it affects only the movement of the snake head.
  All the other segments moves occupying the position of the previous segment,
  that´s why we must always keep track of the snake position (each segment, including
  the snake head, stores its current position and its previous position) */
static void Snake_Game_updateSnakeSegments( node_ptr_t snakeHead )
{
  node_ptr_t tmp = NULL;
  snakeCoord_t nextSegmPos = {0U, 0U};
  snakeSegmDir_t nextSegmDir = SNAKE_HEAD_DIR_MAXNUM;

  if( NULL != snakeHead )
  {
    tmp = snakeHead;
    nextSegmPos.row = snakeHead->segmPrevCoord.row;
    nextSegmPos.column = snakeHead->segmPrevCoord.column;
    nextSegmDir = snakeHead->snakePrevSegmDir;

    /* At this point the head coordinates were already updated
    and its previous position is already saved. The position
    update must occur in a way that the current segment occupies
    the position of the previous segment */
    for(tmp = snakeHead->nxt_node_ptr; tmp != NULL; tmp = tmp->nxt_node_ptr)
    {
      /* save current position and direction */
      tmp->segmPrevCoord.row = tmp->segmCurrentCoord.row;
      tmp->segmPrevCoord.column = tmp->segmCurrentCoord.column;
      tmp->snakePrevSegmDir = tmp->snakeCurrSegmDir;
      /* Update this segment position in a way that this
      segment occupies the position of the previous segment */
      tmp->segmCurrentCoord.row = nextSegmPos.row;
      tmp->segmCurrentCoord.column = nextSegmPos.column;
      tmp->snakeCurrSegmDir = nextSegmDir;

      nextSegmPos.row = tmp->segmPrevCoord.row;
      nextSegmPos.column = tmp->segmPrevCoord.column;
    }
  }
  else
  {
    /* Do nothing since the snake head pointer is
    invalid */
  }
}

void Snake_Game_loop(char charac)
{
  Snake_Game_updateSnakeDirection(Snake, charac);
  Snake_Game_resetBoard();
  Snake_Game_updateFoodPosition(Snake, &foodCoord);
  Snake_Game_updateSnakePosition(Snake);
  Snake_Game_snakeEatFood(Snake, foodCoord);
  Snake_Game_printFood(foodCoord);
  Snake_Game_printSnake(Snake);
  Snake_Game_colisonDetection(Snake);
  Snake_Game_printBoard();
}
