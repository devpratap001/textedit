#ifndef EDITOR_H
#define EDITOR_H

#include <vector>
#include "../include/undo.h"
#include "../include/defs.h"


//initialize the editor screen
int init(struct EditorState&);

//process the key passed via keyboard
int processKey(struct EditorState&, int&);

//move cursor to desired location
void moveCursor(struct EditorState&, int);

//insert char at a location
std::pair<int, int> insertChar(struct EditorState&, int, int, int);

//insert new line after cursor
std::pair<int, int> insertNewLine(struct EditorState&, int, int);

//delete char before cursor
std::pair<int, int> backSpaceLeft(struct EditorState&, int, int);

//delete char after cursor
std::pair<int, int> delChar(struct EditorState&, int, int);

//bring cursor into range of text, to prevent file corruption
void cursorGuard(struct EditorState&);

//handle window change, cursor and scroll guards
void handleWindowChange(struct EditorState&);

//clean terminal before final exit
void quitEditor();

#endif
