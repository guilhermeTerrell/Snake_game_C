#include "types.h"
#include <stdio.h>
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>


static void Snake_enable_raw_mode(struct termios *);
static void Snake_disable_raw_mode(const struct termios *);
static void Snake_set_nonblocking_mode(int *);
static void Snake_restore_blocking_mode(int orig_flags);


void Snake_userInterface(char * ch)
{
  uint8 retVal = 0U;
  struct termios termOriginalConfig;
  int orig_flags;

  /* Get current read() configuration */
  tcgetattr(STDIN_FILENO, &termOriginalConfig);

  /* Set raw mode - By doing this we allow that
   * any character typed by the user will
   * be detected immediatelly without
   * the necessity of pressing enter */
  Snake_enable_raw_mode(&termOriginalConfig);
  /* Set stdin to non-blocking mode - By doing this
   * the code exectuion will not stuck waiting
   * for an user input */
  Snake_set_nonblocking_mode(&orig_flags);

  /* Get input from stdin */
  (void)read(STDIN_FILENO, ch, 1);

  /* Restore original terminal config */
  Snake_disable_raw_mode(&termOriginalConfig);
  /* Restore stdin original config */
  Snake_restore_blocking_mode(orig_flags);
}

static void Snake_enable_raw_mode(struct termios *orig_term)
{
  struct termios term;

  /* Get the current terminal attributes */
  tcgetattr(STDIN_FILENO, orig_term); /* Save original settings */
  term = *orig_term;

  /* Set the terminal to raw mode */
  term.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

static void Snake_disable_raw_mode(const struct termios *orig_term)
{
  /* Restore the original terminal settings */
  tcsetattr(STDIN_FILENO, TCSANOW, orig_term);
}

static void Snake_set_nonblocking_mode(int * orig_flags) {
  if( NULL !=  orig_flags)
  {
    /* Get the file descriptor flags */
    *orig_flags = fcntl(STDIN_FILENO, F_GETFL, 0);

    /* Set the non-blocking flag */
    fcntl(STDIN_FILENO, F_SETFL, *orig_flags | O_NONBLOCK);
  }
  else
  {
    /* Do nothing since its an invalid pointer */
  }
}

static void Snake_restore_blocking_mode(int orig_flags)
{
  /* Restore original file descriptor flags */
  fcntl(STDIN_FILENO, F_SETFL, orig_flags);
}
