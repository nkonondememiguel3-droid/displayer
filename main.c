#include "state.h"
#include "terminal.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static void enableAlternateScreen();
static void disableAlternateScreen();

int main(__attribute__((unused)) int argc,
         __attribute__((unused)) char **argv) {

  State state = {};

  enableRawMode(&state.originalTerminal);

  enableAlternateScreen();
  char c;
  while ((read(STDIN_FILENO, &c, 1) == 1) && (c != 'q')) {
    if (iscntrl(c)) {
      printf("%d\r\n", c);
    } else {
      printf("%d ('%c')\r\n", c, c);
    }
  }

  disableAlternateScreen();
  disableRawMode(&state.originalTerminal);

  return EXIT_SUCCESS;
}

static void enableAlternateScreen() {
  write(STDOUT_FILENO, "\x1b[?1049h\x1b[H", 11);
}

static void disableAlternateScreen() { write(STDOUT_FILENO, "\x1b[?1049l", 8); }
