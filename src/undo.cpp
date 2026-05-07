#include "../include/undo.h"

static void editOp(struct EditorState&, const struct EditOperation&);
static void reverseOp(struct EditorState&, const struct EditOperation&);

void pushUndo(struct EditorState& screen, struct EditOperation &op)
{
    if (!screen.undo.isRecording)
	return;

    if (!screen.undo.undoStack.empty())
    {
	struct EditOperation &last = screen.undo.undoStack.back();
	if (last.operation == op.operation && op.operation == INSERT_CHAR)
	{
	    if(last.x == op.x && ((int)last.data.size() + last.y == op.y) && std::isprint(op.data.at(0)))
	    {
		last.data += op.data;
		return;
	    }
	}
	else if (last.operation == op.operation && op.operation == DELETE_CHAR)
	{
	    if (last.x == op.x && (last.y - 1 == op.y) && std::isprint(op.data.at(0)))
	    {
		last.data += op.data;
		last.y = op.y;
		return;
	    }
	}
    }

    screen.undo.undoStack.push_back(op);
    screen.undo.redoStack.clear();
};

void undo(struct EditorState& screen)
{
    struct UndoSystem &ur = screen.undo;
    if (ur.undoStack.empty())
	return;
    ur.isRecording = false;
    struct EditOperation op = ur.undoStack.back();
    ur.undoStack.pop_back();
    ur.redoStack.push_back(op);
    reverseOp(screen, op);
    ur.isRecording = true;
    cursorGuard(screen);
};

void redo(struct EditorState& screen)
{
    struct UndoSystem &ur = screen.undo;
    if (ur.redoStack.empty())
	return;
    ur.isRecording = false;
    struct EditOperation op = ur.redoStack.back();
    ur.redoStack.pop_back();
    ur.undoStack.push_back(op);
    editOp(screen, op);
    ur.isRecording = true;
    cursorGuard(screen);
};

static void editOp(struct EditorState &screen, const struct EditOperation& op)
{
    switch (op.operation)
    {
	case INSERT_CHAR:
	{
	    if (op.data.at(0) == '\n')
		insertNewLine(screen, op.x, op.y);
	    else
	    {
		for (int i = (int)op.data.size() -1; i >= 0; i--)
		    insertChar(screen, op.data.at(i), op.x, op.y);
	    }
	    break;
	}
	case DELETE_CHAR:
	    for (int i = 0; i < (int)op.data.size(); i++)
		delChar(screen, op.x, op.y);
	    break;
	
	default:
	    break;
    };
};

static void reverseOp(struct EditorState& screen, const struct EditOperation& op)
{
    switch (op.operation)
    {
	case INSERT_CHAR:
	    for (int i = 0; i < (int)op.data.size(); i++)
		delChar(screen, op.x, op.y);
	    break;

	case DELETE_CHAR:
	{
	    if (op.data.at(0) == '\n')
		insertNewLine(screen, op.x, op.y);
	    else
	    {
		for (int i = 0; i < (int)op.data.size(); i++)
		    insertChar(screen, op.data.at(i), op.x, op.y);
	    }
	    break;
	}
	default:
	    break;
    };
};

