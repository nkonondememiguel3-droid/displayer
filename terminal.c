// link: https://linux.die.net/man/3/tcgetattr

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#include "terminal.h"

void enableRawMode(struct termios *origin) {
  if (tcgetattr(STDIN_FILENO, origin) < 0)
    die("tcgetattr");

  struct termios tempTermios = *origin;

  tempTermios.c_iflag &=
      ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
  tempTermios.c_oflag &= ~OPOST;
  tempTermios.c_lflag &= ~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);
  tempTermios.c_cflag &= ~(CSIZE | PARENB);
  tempTermios.c_cflag |= CS8;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &tempTermios) < 0)
    die("tcsetattr");
}

void disableRawMode(const struct termios *origin) {
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, origin) < 0)
    die("[disableRawMode:tcsetattr]");
}

void die(const char *func) {
  fprintf(stderr, "error occurred in: ");
  perror(func);
  exit(1);
}
