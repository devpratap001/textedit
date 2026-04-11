#include <string>
#include "../include/render.h"
#include "../include/terminalMode.h"

#define TAB_STOP 4
#define SPACES(x) (TAB_STOP - (x % TAB_STOP))

static void drawRows(struct EditorState&, std::string&);
static void positionCursor(struct EditorState&, std::string&);
static void drawStatus(struct EditorState&, std::string&);
static void drawMessage(struct EditorState&, std::string&);

int cyToRy(const std::string&, int);

void refreshScreen(struct EditorState &screen)
{
    std::string buffer;
    hideCursor(buffer);
    clearScreen(buffer);
    
    drawRows(screen, buffer);
    drawStatus(screen, buffer);
    drawMessage(screen, buffer);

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
	    buffer = buffer + "\x1B[38;5;244m" +  "~" + "\x1B[0m";
	else
	{
	    std::string line = "";
	    int rx = 0;
	    for (auto i: screen.text[filerow])
	    {
		if (i == '\t')
		{
		    line.append(SPACES(rx), ' ');
		    rx += SPACES(rx);
		}
		else
		{
		    line.append(1, i);
		    rx++;
		}
	    }
	    int len = line.size();
	    if (len < screen.colOffset)
		len = 0;
	    else
		len -= screen.colOffset;

	    if (len > screen.cols)
		len = screen.cols;
	    if (len > 0)
		buffer.append(line.c_str() + screen.colOffset, len);
	}
	buffer += "\x1B[K";
	buffer += "\r\n";
    }
    return;
};

static void drawStatus(struct EditorState &screen, std::string &buffer)
{
    buffer += "\x1B[K";
    buffer += "\x1B[7m";
    std::string name = screen.filename.empty()? "[No Name]" : screen.filename;
    
    std::string status = name + " - " + std::to_string(screen.text.size()) + " lines";

    if (screen.dirty)
	status += "(modefied)";

    std::string rstatus = std::to_string(screen.cursor_x + 1) + ", " + std::to_string(screen.cursor_y + 1) + "/" + std::to_string(screen.text.size());
    if ((int)status.size() > screen.cols)
	status = status.substr(0, screen.cols);
    buffer += status;

    int status_len = status.size();
    while (screen.cols > status_len)
    {
	if (status_len + (int)rstatus.size() == screen.cols)
	{
	    buffer += rstatus;
	    break;
	}
	else
	{
	    buffer += " ";
	    status_len++;
	}
    }

    buffer += "\x1B[m";
    buffer += "\r\n";
};

static void drawMessage(struct EditorState &screen, std::string &buffer)
{
    buffer += "\x1B[K";
    if (!screen.statusMessage.empty())
	buffer += screen.statusMessage.substr(0, screen.cols);
};

static void positionCursor(struct EditorState &screen, std::string &buffer)
{
    int r = screen.cursor_x - screen.rowOffset;
    int c;
    if ((int)screen.text.size() > screen.cursor_x)
	c = cyToRy(screen.text.at(screen.cursor_x), screen.cursor_y) - screen.colOffset;
    else
	c = 0;
    moveCursor(r, c , buffer);
};

int cyToRy(const std::string &line, int cy)
{
    int ry = 0;
    for (int i = 0; i < cy; i++)
    {
	if (line.at(i) == '\t')
	    ry += SPACES(ry);
	else
	    ry++;
    }
    return ry;
};
