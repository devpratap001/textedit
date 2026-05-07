#include <iostream>
#include <csignal>
#include <sys/select.h>
#include "../include/terminalMode.h"
#include "../include/editor.h"
#include "../include/render.h"
#include "../include/parseFiles.h"


volatile std::sig_atomic_t gSignalStatus = 0;

void handleResize(int signal)
{
    gSignalStatus = signal;
};

int main(int argc, char** argv)
{
    signal(SIGWINCH, handleResize);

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
	if (gSignalStatus)
	{
	    gSignalStatus = 0;
	    handleWindowChange(Edit);
	}
	refreshScreen(Edit);

	fd_set set;
	FD_ZERO(&set);
	FD_SET(STDIN_FILENO, &set);
	struct timeval timeout;
	timeout.tv_sec = 0;
	timeout.tv_usec = 50000;

	int ready = select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout);
	int status = 1;
	if (ready > 0)
	{
	    int ch = readKey();
	    status = processKey(Edit, ch);
	}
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
