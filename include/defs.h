#ifndef DEFS_H
#define DEFS_H

//defines undo operation types
enum UndoOp
{
    INSERT_CHAR,
    DELETE_CHAR,
    INSERT_LINE,
    DELETE_LINE
};

//defines any peraticular operation(key press)
struct EditOperation
{
    UndoOp operation;		//operation type
    int x, y;			//coordinates
    std::string data;		//data
};

//defines undo/redo state of editor
struct UndoSystem
{
    bool isRecording;
    std::vector<EditOperation> undoStack;
    std::vector<EditOperation> redoStack;
};

//defines editor state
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
    struct UndoSystem undo;
};

#endif
