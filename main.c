#include "terminal.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

int main(__attribute__((unused)) int argc,
         __attribute__((unused)) char **argv) {

  struct termios originalTerminal;
  enableRawMode(&originalTerminal);

  char c;
  while ((read(STDIN_FILENO, &c, 1) == 1) && (c != 'q')) {
    if (iscntrl(c)) {
      printf("%d\r\n", c);
    } else {
      printf("%d ('%c')\r\n", c, c);
    }
  }

  disableRawMode(&originalTerminal);
  return EXIT_SUCCESS;
}
