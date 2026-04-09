#include <fstream>
#include <ios>
#include <string>
#include "../include/parseFiles.h"

bool readFile(struct EditorState &screen, std::string &filename)
{
    std::fstream fptr;
    fptr.open(filename.c_str(), std::fstream::in | std::fstream::out | std::fstream::trunc);
    if (!fptr.is_open())
	return false;

    std::string line;
    while (std::getline(fptr, line))
    {
	screen.text.push_back(line);
    }
    screen.filename = filename;
    fptr.close();
    return true;
};

bool writeFile(struct EditorState &screen)
{
    if (screen.filename == "")
    {
	screen.statusMessage = "Bad filename! provide valid name";
	return false;
    }
    std::ofstream fptr;
    std::string fname = screen.filename + ".tmp";
    fptr.open(fname.c_str());

    if (!fptr.is_open())
    {
	screen.statusMessage = "can't open file for writing!";
	return false;
    }

    for (int i = 0 ;i < (int)screen.text.size(); i++ )
    {
	fptr << screen.text[i].c_str();
	if (i < (int)screen.text.size() -1 )
	    fptr << '\n';
    }
    if (!fptr.good())
    {
	fptr.close();
	std::remove(fname.c_str());
	screen.statusMessage = "write operation on file failed!";
	return false;
    }
    fptr.close();
    std::rename(fname.c_str(), screen.filename.c_str());
    screen.dirty = false;
    screen.statusMessage = "write operation successfull";
    return true;
};
