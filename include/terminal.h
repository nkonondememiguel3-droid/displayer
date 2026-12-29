#ifndef displayer_terminal_h
#define displayer_terminal_h

#include <termios.h>
#include <unistd.h>

typedef struct {
  struct termios originalTerminal;
} State;

// getting the original terminal from the state of the program.
void enableRawMode(struct termios* origin);
void disableRawMode(const struct termios* origin);
void die(const char *funcName);

#endif // displayer_terminal_h
