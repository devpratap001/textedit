#include <vector>
#include <string>
#include "../include/terminalMode.h"
#include "../include/editor.h"
#include "../include/render.h"


int init(struct EditorState&);
int processKey(struct EditorState&, int&);
static void moveCursor(struct EditorState&, int);
static void scroll(struct EditorState&);
static void insertChar(struct EditorState&, int);
static void insertNewLine(struct EditorState&);
static void backSpaceLeft(struct EditorState&);
static void delChar(struct EditorState&);

int init(struct EditorState &screen)
{
    screen.cursor_x = 0;
    screen.cursor_y = 0;
    screen.rowOffset = 0;
    screen.colOffset = 0;
    screen.running = true;
    screen.dirty = false;
    screen.text.clear();
    screen.scrolOff = 10;
    if (!getWindowSize(screen.rows, screen.cols))
    {
	return 0;	
    }
    screen.rows -= 2;
    screen.statusMessage = " ";
    screen.filename = "";
    return 1;
};

int processKey(struct EditorState &screen, int &ch)
{
    switch (ch)
    {
	case CTRL_Q:
	    return 0;

	case CTRL_S:
	    return 2;

	case ARROW_UP:
	case ARROW_DOWN:
	case ARROW_RIGHT:
	case ARROW_LEFT:
	    moveCursor(screen, ch);
	    break;

	case HOME_KEY: 
	    screen.cursor_y = 0;
	    break;

	case END_KEY:
	    if (screen.cursor_x < (int)screen.text.size())
		screen.cursor_y = (int)screen.text[screen.cursor_x].size();
	    break;

	case PAGE_UP:
	case PAGE_DOWN:
	{
	    int scr_rows = screen.rows;
	    while(scr_rows--)
		moveCursor(screen, ch == PAGE_UP? ARROW_UP: ARROW_DOWN );
	    break;
	}
	case ENTER:
	    insertNewLine(screen);
	    break;

	case BACKSPACE:
	    backSpaceLeft(screen);
	    break;

	case DEL_KEY:
	    delChar(screen);
	    break;

	case '\t':
	    insertChar(screen, '\t');
	    break;
	default:
	    if (std::isprint(ch))
		insertChar(screen, ch);
	    break;
    };
    scroll(screen);
    return 1;
};

void quitEditor()
{
    std::string ab;
    clearScreen(ab);
    write(ab);
};

static void insertNewLine(struct EditorState &screen)
{
    if (screen.cursor_y == 0)
	screen.text.insert(screen.text.begin() + screen.cursor_x, "");
    else
    {
	std::string &row = screen.text[screen.cursor_x];
	std::string newrow = row.substr(screen.cursor_y);
	row.erase(screen.cursor_y);
	screen.text.insert(screen.text.begin() + screen.cursor_x + 1, newrow);
    }
    screen.cursor_x++;
    screen.cursor_y = 0;
    screen.dirty = true;
};

static void insertChar(struct EditorState &screen, int ch)
{
    if (screen.cursor_x == static_cast<int>(screen.text.size()))
	screen.text.push_back("");
    screen.text[screen.cursor_x].insert(screen.cursor_y, 1, ch);
    screen.cursor_y++;
    screen.dirty= true;
};

static void backSpaceLeft(struct EditorState& screen)
{
    if (screen.cursor_x == (int)screen.text.size())
	return;
    if (screen.cursor_y > 0 )
    {
	screen.text[screen.cursor_x].erase(screen.cursor_y -1, 1);
	screen.cursor_y--;
    }
    else if (screen.cursor_y == 0 && screen.cursor_x > 0)
    {
	int prevlen = (int)screen.text[screen.cursor_x -1].size();
	screen.text[screen.cursor_x -1] += screen.text[screen.cursor_x];
	screen.text.erase(screen.text.begin() + screen.cursor_x);
	screen.cursor_x--;
	screen.cursor_y = prevlen;
    }
    screen.dirty = true;
};

static void delChar(struct EditorState &screen)
{
    if (screen.cursor_x == (int)screen.text.size())
	return;
    std::string &row = screen.text[screen.cursor_x];
    if (screen.cursor_y < (int)row.size())
	row.erase(screen.cursor_y, 1);
    else if (screen.cursor_y == (int)row.size() && screen.cursor_x < ((int)screen.text.size() -1))
    {
	row += screen.text[screen.cursor_x + 1];
	screen.text.erase(screen.text.begin() + screen.cursor_x + 1);
    }
    screen.dirty = true;
};

static void moveCursor(struct EditorState &screen, int key)
{
    switch (key)
    {
	case ARROW_UP:
	    if (screen.cursor_x > 0)
		screen.cursor_x--;
	    break;
	case ARROW_DOWN:
	    if (screen.cursor_x < (int)screen.text.size() -1)
		screen.cursor_x++;
	    break;
	case ARROW_RIGHT:
	    if (screen.cursor_x < (int)screen.text.size())
	    {
		int rowlen = (int)screen.text[screen.cursor_x].size();
		if (screen.cursor_y < rowlen)
		    screen.cursor_y++;
		else if (screen.cursor_y == rowlen && screen.cursor_x < ((int)screen.text.size() -1) )
		{
		    screen.cursor_x++;
		    screen.cursor_y = 0;
		}
	    }
	    break;
	case ARROW_LEFT:
	    if (screen.cursor_y > 0 )
		screen.cursor_y--;
	    else if (screen.cursor_y == 0 && screen.cursor_x > 0)
	    {
		screen.cursor_x--;
		screen.cursor_y = (int)screen.text[screen.cursor_x].size();
	    }
	    break;
    };
    if (screen.cursor_x < (int)screen.text.size())
    {
	int rowlen = (int)screen.text[screen.cursor_x].size();
	if (screen.cursor_y > rowlen)
	    screen.cursor_y = rowlen;
    }
    else
	screen.cursor_y = 0;
};

static void scroll(struct EditorState &screen)
{
    int ry = 0;
    if (screen.cursor_x < (int)screen.text.size())
	ry = cyToRy(screen.text.at(screen.cursor_x), screen.cursor_y);

    if (screen.cursor_x < screen.rowOffset)
	screen.rowOffset = screen.cursor_x;
    else if (screen.cursor_x >= screen.rowOffset + screen.rows)
	screen.rowOffset = screen.cursor_x + 1 - screen.rows;
    
    if (ry < screen.colOffset + screen.cols - screen.scrolOff)
    {
	screen.colOffset = ry + screen.scrolOff - screen.cols;
	if (screen.colOffset < 0)
	    screen.colOffset = 0;
    }
    else if (ry >= screen.colOffset + screen.cols)
	screen.colOffset = ry + 1 - screen.cols;
};
