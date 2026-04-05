#ifndef PARSE_FILES_H
#define PARSE_FILES_H

#include "../include/editor.h"

// open file for reading contents
bool readFile(struct EditorState&, std::string&);

//save file contents to disk
bool writeFile(struct EditorState&);

#endif
