#include <iostream>
#include "../include/terminalMode.h"
#include "../include/editor.h"
#include "../include/render.h"

int main(int argc, char** argv)
{
    enableRawMode();
    
    struct EditorState Edit;
    init(Edit);
    while (true)
    {
	refreshScreen();
	int ch = readKey();
	bool status = processKey(Edit, ch);
	if (!status)
	    break;
    };

    disableRawMode();
    return 0;
};
