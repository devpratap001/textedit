#ifndef UNDO_H
#define UNDO_H

#include <string>
#include <vector>
#include "../include/editor.h"
#include "../include/defs.h"

//push changes to undo stack
void pushUndo(struct EditorState&, struct EditOperation&);

//undo any operation
void undo(struct EditorState&);

//redo any operation
void redo(struct EditorState&);

#endif
