#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <signal.h>
#include "../include/terminalMode.h"

#define CTRL_KEY(k) ((k) & 0x1F)

static struct termios orig_termios;


void disableRawMode();
void signalhandler(int);
void enableRawMode();
int readKey();
static int parseCode(char[], size_t);


void disableRawMode()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    return;
};

void signalHandler(int signal)
{
    disableRawMode();
    exit(1);
};

void enableRawMode()
{
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    
    atexit(disableRawMode);
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
    raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP);
    raw.c_oflag &= ~(OPOST);

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    return;
};

int readKey()
{
    char ch;
    while (read(STDIN_FILENO, &ch, 1) != 1)
	;

    // read control + key combinations
    if (ch == CTRL_KEY('s'))
	return CTRL_S;
    else if (ch == CTRL_KEY('q'))
	return CTRL_Q;
    else if (ch == 127 || ch == '\b' || ch == CTRL_KEY('h'))
	return BACKSPACE;
    else if (ch == 13 || ch == '\r')
	return ENTER;

    // handle ansi escape codes
    if (ch == 0x1B)
    {
	char code[4];
	return parseCode(code, 4);
    }
    else
	return ch;
};

static int parseCode(char code[], size_t length)
{
    if (read(STDIN_FILENO, &code[0], 1) != 1)
        return 0x1B;
    if (read(STDIN_FILENO, &code[1], 1) != 1)
	return 0x1B; 
    if (code[0] != '[')
	return 0x1B;
    if (code[1] >= '0' && code[1] <= '9')
    {
	if (read(STDIN_FILENO, &code[2], 1) != 1)
	    return 0x1B;
	if (code[2] == '~')
	{
	    switch(code[1])
	    {
		case '1':
		    return HOME_KEY;
		case '3':
		    return DEL_KEY;
		case '4':
		    return END_KEY;
		case '5':
		    return PAGE_UP;
		case '6':
		    return PAGE_DOWN;
		case '7':
		    return HOME_KEY;
		case '8':
		    return END_KEY;
	    };
	}
    }
    else
    {
	switch(code[1])
	{
	    case 'A':
		return ARROW_UP;
	    case 'B':
		return ARROW_DOWN; 
	    case 'C':
		return ARROW_RIGHT;
	    case 'D':
		return ARROW_LEFT;
	    case 'H':
		return HOME_KEY;
	    case 'F':
		return END_KEY;
	};
    }
    return 0x1B;
};
