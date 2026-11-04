#include "terminal.h"
#include "state.h"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

void enableRawMode() {
  if (tcgetattr(STDIN_FILENO, &_global_state_.originalTerminalState) == -1)
    die("tcgetattr");

  atexit(disableRawMode);

  struct termios rawTerminal = _global_state_.originalTerminalState;
  rawTerminal.c_iflag &= ~(ICRNL | IXON);
  rawTerminal.c_oflag &= ~(OPOST);
  rawTerminal.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &rawTerminal) == -1)
    die("tcsetattr");
}

void disableRawMode() {
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH,
                &_global_state_.originalTerminalState) == -1)
    die("tcsetattr");
}

void die(const char *func) {
  perror(func);
  exit(1);
}
