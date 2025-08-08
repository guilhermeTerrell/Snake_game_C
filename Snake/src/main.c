/* External includes */
#include "Snake_Game.h"
#include "Snake_userInterface.h"
#include "unistd.h"
/* Own includes */




int main(void)
{
  char charac = ' ';

  Snake_Game_initSnake();

  while( !snakeColisionDetected )
  {
    /* Update user command */
    Snake_userInterface(&charac);
    /* Run game loop */
    Snake_Game_loop(charac);
    /* Wait a little */
    (void)usleep(100000);
  }

  return 0;
}
