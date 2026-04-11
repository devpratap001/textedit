#ifndef EDITOR_H
#define EDITOR_H

#include <vector>

// editor state; data, size, cursor, etc.
struct EditorState
{
    int cursor_x, cursor_y;
    int rowOffset, colOffset;
    int rows, cols;
    int scrolOff;
    bool running, dirty;
    std::vector<std::string> text;
    std::string statusMessage;
    std::string filename;
};

//initialize the editor screen
int init(struct EditorState&);

//process the key passed via keyboard
int processKey(struct EditorState&, int&);

//clean terminal before final exit
void quitEditor();

#endif
