#ifndef displayer_state_h
#define displayer_state_h

#include <termios.h>

typedef struct {
  struct termios originalTerminalState;
} _State_;

static _State_ _global_state_ = {0};

void die(const char *func); // the function name that produced the error.

#endif // displayer_state_h
