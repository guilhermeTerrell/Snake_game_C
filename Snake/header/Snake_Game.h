#ifndef SNAKE_GAME_H_
#define SNAKE_GAME_H_

#include "types.h"

typedef enum snakeSegmDir_e
{
  SNAKE_HEAD_DIR_LEFT   = 0b00000001,
  SNAKE_HEAD_DIR_RIGHT  = 0b00000011,
  SNAKE_HEAD_DIR_UP     = 0b00010000,
  SNAKE_HEAD_DIR_DOWN   = 0b00110000,
  SNAKE_HEAD_DIR_MAXNUM = 0b11111111 /* Do not use this */
} snakeSegmDir_t;

typedef struct snakeCoord_st
{
  uint8 row;
  uint8 column;
} snakeCoord_t;

typedef struct foodCoord_st
{
  uint8 row;
  uint8 column;
} foodCoord_t;

extern boolean snakeColisionDetected;

extern void Snake_Game_initSnake(void);
extern void Snake_Game_loop(char);

#endif /* end of SNAKE_H_ */
