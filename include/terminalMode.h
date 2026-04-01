#ifndef TERMINAL_MODE_H
#define TERMINAL_MODE_H

//enable raw mode in terminal
void enableRawMode();

//disable raw mode in terminal
void disableRawMode();

//ANSI escape codes
enum SpecialKey
{
    ENTER = 13,
    BACKSPACE = 127,

    ARROW_UP = 500,
    ARROW_DOWN,
    ARROW_LEFT,
    ARROW_RIGHT,
    DEL_KEY,
    HOME_KEY,
    END_KEY,
    PAGE_UP,
    PAGE_DOWN,
    CTRL_S,
    CTRL_Q
};

//read keyboard keys and escape sequences
int readKey();

//

#endif
