#include "TextEditor.h" 
#include <iomanip> 

// Constructor implementation
TextEditor::TextEditor(const std::string& fname) : filename(fname) {
    loadFile();
}

// Private loadFile implementation
void TextEditor::loadFile() {
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
        std::cout << "[File loaded successfully: " << filename << "]" << std::endl;
    }
    else {
        std::cout << "[New file will be created: " << filename << "]" << std::endl;
    }
}

// display implementation
void TextEditor::display() {
    if (lines.empty()) {
        std::cout << "[File is empty]" << std::endl;
        return;
    }
    std::cout << "--- Content of " << filename << " ---" << std::endl;
    for (size_t i = 0; i < lines.size(); ++i) {
        std::cout << std::setw(4) << i + 1 << " | " << lines[i] << std::endl;
    }
    std::cout << "---------------------------------" << std::endl;
}

// addLine implementation
void TextEditor::addLine(const std::string& newLine) {
    lines.push_back(newLine);
    std::cout << "[Line added]" << std::endl;
}

// deleteLine implementation
void TextEditor::deleteLine(int lineNumber) {
    if (lineNumber > 0 && lineNumber <= lines.size()) {
        lines.erase(lines.begin() + (lineNumber - 1));
        std::cout << "[Line " << lineNumber << " deleted]" << std::endl;
    }
    else {
        std::cout << "[Error: Invalid line number]" << std::endl;
    }
}

// saveFile implementation
void TextEditor::saveFile() {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (const std::string& line : lines) {
            file << line << std::endl;
        }
        file.close();
        std::cout << "[Changes saved successfully to " << filename << "]" << std::endl;
    }
    else {
        std::cerr << "[Error: Could not open file for writing]" << std::endl;
    }
}

// editLine implementation
void TextEditor::editLine(int lineNumber, const std::string& newLineText) {
    if (lineNumber > 0 && lineNumber <= lines.size()) {
        lines[lineNumber - 1] = newLineText;
        std::cout << "[Line " << lineNumber << " updated]" << std::endl;
    }
    else {
        std::cout << "[Error: Invalid line number]" << std::endl;
    }
}

// search implementation
void TextEditor::search(const std::string& query) {
    std::cout << "--- Search Results for \"" << query << "\" ---" << std::endl;
    bool found = false;

    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].find(query) != std::string::npos) {
            std::cout << "Line " << i + 1 << ": " << lines[i] << std::endl;
            found = true;
        }
    }

    if (!found) {
        std::cout << "[No matches found]" << std::endl;
    }
    std::cout << "-----------------------------------" << std::endl;
}
