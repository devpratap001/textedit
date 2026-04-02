#include <iostream>
#include "../include/terminalMode.h"
#include "../include/editor.h"
#include "../include/render.h"

int main(int argc, char** argv)
{
    enableRawMode();

    init();
    while (true)
    {
	refreshScreen();
	int ch = readKey();
	bool status = processKey(ch);
	if (!status)
	    break;
    };

    disableRawMode();
    return 0;
};
