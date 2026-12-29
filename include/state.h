#ifndef DISPLAYER_STATE_H
#define DISPLAYER_STATE_H

#include <termios.h>

typedef struct {
  struct termios originalTerminal;
} State;

void die (const char *func);

#endif // DISPLAYER_STATE_H

