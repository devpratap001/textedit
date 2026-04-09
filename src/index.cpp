#include <iostream>
#include "../include/terminalMode.h"
#include "../include/editor.h"
#include "../include/render.h"
#include "../include/parseFiles.h"

int main(int argc, char** argv)
{
    std::string filename;
    if (argc == 1)
	filename = "";
    else if (argc == 2)
	filename = argv[1];
    else
    {
	std::cerr<< "too many arguuments found!!" << std::endl;
	exit(1);
    }
    enableRawMode();
    
    struct EditorState Edit;
    init(Edit);

    if (filename != "")
    {
	if (!readFile(Edit, filename))
	{
	    disableRawMode();
	    std::cerr << "failed to read file!!" << std::endl;
	    exit(1);
	}
    }

    while (true)
    {
	refreshScreen(Edit);
	int ch = readKey();
	int status = processKey(Edit, ch);
	if (!status)
	    break;
	else if (status == 2)
	{
	    if (writeFile(Edit))
		break;
	}
    };

    disableRawMode();
    quitEditor();
    return 0;
};
