#include <iostream>
#include <vector>
#include "../include/parseFiles.h"
#include "../include/terminalMode.h"

int main(int argc, char** argv)
{
    std::vector<int> vals;
    enableRawMode();
    while(true)
    {
	int ch = readKey();
	if (ch == CTRL_S )
	{
	    disableRawMode();
	    for (auto i: vals)
		std::cout << i << " ";
	    std::cout << std::endl;
	    break;
	}
	else if (ch == CTRL_Q)
	{
	    disableRawMode();
	    break;
	}
	else
	    vals.push_back(ch);
    };
    disableRawMode();
    return 0;
};
