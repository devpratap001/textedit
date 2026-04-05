#include <string>
#include "../include/render.h"
#include "../include/terminalMode.h"

static void drawRows(struct EditorState&, std::string&);
static void positionCursor(struct EditorState&, std::string&);

void refreshScreen(struct EditorState &screen)
{
    std::string buffer;
    hideCursor(buffer);
    clearScreen(buffer);
    
    drawRows(screen, buffer);
    positionCursor(screen, buffer);

    showCursor(buffer);
    write(buffer);
    return;
};

static void drawRows(struct EditorState &screen, std::string &buffer)
{
    for (int r = 0; r < screen.rows; r++)
    {
	int filerow = r + screen.rowOffset;
	if (filerow >= (int)screen.text.size())
	    buffer += "~";
	else
	{
	    std::string line = screen.text[filerow];
	    if (screen.colOffset >= (int)line.size())
		line = "";
	    else
		line = line.substr(screen.colOffset, screen.cols);

	    buffer += line;
	}
	buffer += "\x1B[K";
	if (r < screen.rows -1)
	    buffer += "\r\n";
    }
    return;
};

static void positionCursor(struct EditorState &screen, std::string &buffer)
{
    int r = screen.cursor_x - screen.rowOffset;
    int c = screen.cursor_y - screen.colOffset;
    moveCursor(r, c, buffer);
};
