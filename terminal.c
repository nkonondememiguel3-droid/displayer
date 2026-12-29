// link: https://linux.die.net/man/3/tcgetattr

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#include "terminal.h"

void enableRawMode(struct termios *origin) {
  if (tcgetattr(STDIN_FILENO, origin) < 0)
    die("tcgetattr");

  struct termios termios_p = *origin;

  termios_p.c_iflag &=
      ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
  termios_p.c_oflag &= ~OPOST;
  termios_p.c_lflag &= ~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);
  termios_p.c_cflag &= ~(CSIZE | PARENB);
  termios_p.c_cflag |= CS8;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &termios_p) < 0)
    die("tcsetattr");
}

void disableRawMode(const struct termios *origin) {
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, origin) < 0)
    die("[disableRawMode:tcsetattr]");
}

void die(const char *func) {
  perror(func);
  exit(1);
}
