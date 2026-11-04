#ifndef displayer_terminal_h
#define displayer_terminal_h

#include <termios.h>
#include <unistd.h>

// getting the original terminal from the state of the program.
extern void enableRawMode();
extern void disableRawMode();

#endif // displayer_terminal_h
