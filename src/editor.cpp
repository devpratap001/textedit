#include <vector>
#include <string>
#include "../include/terminalMode.h"

static struct EditorState
{
    int cursor_x, cursor_y;
    int rowOffset, colOffset;
    int rows, cols;
    bool running, dirty;
    std::vector<std::string> text;
    std::string statusMessage;
}Editor;

static struct EditorState screen;


int init(void);
int processKey(int&);
void shiftRow(int);
void shiftCol(int);

int init()
{
    screen.cursor_x = 0;
    screen.cursor_y = 0;
    screen.rowOffset = 0;
    screen.colOffset = 0;
    screen.running = true;
    screen.dirty = false;
    screen.text.clear();
    if (!getWindowSize(screen.rows, screen.cols))
    {
	return 0;	
    }
    screen.statusMessage = " ";
    return 1;
};

int processKey(int &ch)
{
    if (ch == CTRL_Q)
	return 0;
    return 1;
};

void shiftRow(int index)
{
    if (index > 0)
    {
	if (screen.cursor_x + index >= screen.rows)
	    screen.rowOffset += index;
	else
	    screen.cursor_x += index;
    }
    else if (index < 0)
    {
	if (screen.rowOffset + index >= 0)
	    screen.rowOffset += index;
	else
	    screen.cursor_x += index;
    }
    if (screen.cursor_x < 0)
	screen.cursor_x = 0;
};

void shiftCol(int index)
{
    if (index > 0)
    {
	if (screen.cursor_y + index >= screen.cols)
	    screen.colOffset += index;
	else
	    screen.cursor_y += index;
    }
    else if (index < 0)
    {
	if (screen.colOffset + index >= 0)
	    screen.colOffset += index;
	else
	    screen.cursor_y += index;
    }
    if (screen.cursor_y < 0)
	screen.cursor_y = 0;
};
