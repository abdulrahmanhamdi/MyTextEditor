#pragma once // Modern C++ way to prevent including a header multiple times

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

class TextEditor {
private:
    std::string filename;
    std::vector<std::string> lines;

    // Private helper function to load content from file
    void loadFile();

public:
    // Constructor: Initializes the editor with a filename
    TextEditor(const std::string& fname);

    // Displays the content (lines) to the console
    void display();

    // Adds a new line of text to the buffer
    void addLine(const std::string& newLine);

    // Deletes a specific line by number
    void deleteLine(int lineNumber);

    // Saves the current content (from vector) back to the file
    void saveFile();

    void editLine(int lineNumber, const std::string& newLineText);

    void search(const std::string& query);
};