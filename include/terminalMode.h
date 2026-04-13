#ifndef TERMINAL_MODE_H
#define TERMINAL_MODE_H

#include <string>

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
    CTRL_Q,
    CTRL_R,
    CTRL_U
};

//read keyboard keys and escape sequences
int readKey();

//read terminal window size
bool getWindowSize(int&, int&);

//clear terminal screen
void clearScreen(std::string&);

//write buffer to terminal
void write(std::string&);

//move cursor to different location
void moveCursor(int, int, std::string&);

//hind/show cursor on screen
void hideCursor(std::string&);
void showCursor(std::string&);

#endif
