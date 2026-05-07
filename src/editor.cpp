#include <vector>
#include <string>
#include "../include/terminalMode.h"
#include "../include/editor.h"
#include "../include/render.h"
#include "../include/undo.h"


int init(struct EditorState&);
int processKey(struct EditorState&, int&);
void moveCursor(struct EditorState&, int);
void scroll(struct EditorState&);
std::pair<int, int> insertChar(struct EditorState&, int, int, int);
std::pair<int, int> insertNewLine(struct EditorState&, int, int);
std::pair<int, int> backSpaceLeft(struct EditorState&, int, int);
std::pair<int, int> delChar(struct EditorState&, int, int);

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
    screen.undo.undoStack.clear();
    screen.undo.redoStack.clear();
    screen.undo.isRecording = true;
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
    std::pair<int, int> position = std::make_pair(screen.cursor_x, screen.cursor_y);
    switch (ch)
    {
	case CTRL_Q:
	    return 0;

	case CTRL_S:
	    return 2;

	case CTRL_U:
	    undo(screen);
	    break;
	
	case CTRL_R:
	    redo(screen);
	    break;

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
	    position = insertNewLine(screen, screen.cursor_x, screen.cursor_y);
	    screen.cursor_x = position.first;
	    screen.cursor_y = position.second;
	    break;

	case BACKSPACE:
	    position = backSpaceLeft(screen, screen.cursor_x, screen.cursor_y);
	    screen.cursor_x = position.first;
	    screen.cursor_y = position.second;
	    break;

	case DEL_KEY:
	    position = delChar(screen, screen.cursor_x, screen.cursor_y);
	    screen.cursor_x = position.first;
	    screen.cursor_y = position.second;
	    break;

	case '\t':
	    position = insertChar(screen, '\t', screen.cursor_x, screen.cursor_y);
	    screen.cursor_x = position.first;
	    screen.cursor_y = position.second;
	    break;
	default:
	    if (std::isprint(ch))
	    {
		position = insertChar(screen, ch, screen.cursor_x, screen.cursor_y);
		screen.cursor_x = position.first;
		screen.cursor_y = position.second;
	    }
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

std::pair<int, int> insertNewLine(struct EditorState &screen, int _x, int _y)
{
    struct EditOperation op;
    op.x = _x;
    op.y = _y;
    op.operation = INSERT_CHAR;
    op.data.append(1, '\n');
    if (_y == 0)
	screen.text.insert(screen.text.begin() + _x, "");
    else
    {
	std::string &row = screen.text[_x];
	std::string newrow = row.substr(_y);
	row.erase(_y);
	screen.text.insert(screen.text.begin() + _x + 1, newrow);
    }
    _x++;
    _y = 0;
    screen.dirty = true;
    pushUndo(screen, op);
    return std::make_pair(_x, _y);
};

std::pair<int, int> insertChar(struct EditorState &screen, int ch, int _x, int _y)
{
    if (_x == static_cast<int>(screen.text.size()))
	screen.text.push_back("");

    struct EditOperation op;
    op.x = _x;
    op.y = _y;
    op.operation = INSERT_CHAR;
    op.data.append(1, ch);

    screen.text[_x].insert(_y, 1, ch);
    _y++;
    screen.dirty= true;

    pushUndo(screen, op);
    return std::make_pair(_x, _y);
};

std::pair<int, int> backSpaceLeft(struct EditorState& screen, int _x, int _y)
{
    if (_x == (int)screen.text.size())
	return std::make_pair(_x, _y);

    struct EditOperation op;
    op.operation = DELETE_CHAR;
    op.data.append(1, '\n');
    if (_y > 0 )
    {
	op.data[0] = screen.text.at(_x).at(_y -1);
	screen.text[_x].erase(_y -1, 1);
	_y--;
    }
    else if (_y == 0 && _x > 0)
    {
	int prevlen = (int)screen.text[_x -1].size();
	screen.text[_x -1] += screen.text[_x];
	screen.text.erase(screen.text.begin() + _x);
	_x--;
	_y = prevlen;
    }
    op.x = _x;
    op.y = _y;
    screen.dirty = true;

    pushUndo(screen, op);
    return std::make_pair(_x, _y);
};

std::pair<int, int> delChar(struct EditorState &screen, int _x, int _y)
{
    if (_x == (int)screen.text.size())
	return std::make_pair(_x, _y);

    struct EditOperation op;
    op.operation = DELETE_CHAR;

    std::string &row = screen.text[_x];
    if (_y < (int)row.size())
    {
	op.data.append(1, row.at(_y));
	row.erase(_y, 1);
    }
    else if (_y == (int)row.size() && _x < ((int)screen.text.size() -1))
    {
	row += screen.text[_x + 1];
	screen.text.erase(screen.text.begin() + _x + 1);
	op.data.append(1, '\n');
    }
    op.x = _x;
    op.y = _y;
    screen.dirty = true;

    pushUndo(screen, op);
    return std::make_pair(_x, _y);
};

void moveCursor(struct EditorState &screen, int key)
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

void scroll(struct EditorState &screen)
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

void cursorGuard(struct EditorState &screen)
{
    if (screen.cursor_x >= (int)screen.text.size())
	screen.cursor_x = (int)screen.text.size() -1;
    
    if (screen.cursor_y > (int)screen.text.at(screen.cursor_x).size())
	screen.cursor_y = (int)screen.text.at(screen.cursor_x).size();
};

void handleWindowChange(struct EditorState &screen)
{
    if (getWindowSize(screen.rows, screen.cols))
	screen.rows -= 2;
    
    if (screen.cursor_y >= screen.colOffset + screen.cols)
	screen.cursor_y = screen.colOffset + screen.cols -1;
    if (screen.cursor_x >= screen.rowOffset + screen.rows)
	screen.cursor_x = screen.rowOffset + screen.rows -1;

    scroll(screen);
};
