#include "TextEditor.h" // Include the header file we just defined
#include <iomanip> // For std::setw (formatting line numbers)

// Constructor implementation
TextEditor::TextEditor(const std::string& fname) : filename(fname) {
    loadFile(); // Call the private load function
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
        // If file doesn't exist, it's not an error.
        // It will be created on the first save.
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
        // std::setw(4) ensures line numbers are aligned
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
    // Check for valid line number (1-based index)
    if (lineNumber > 0 && lineNumber <= lines.size()) {
        lines.erase(lines.begin() + (lineNumber - 1)); // Convert to 0-based index
        std::cout << "[Line " << lineNumber << " deleted]" << std::endl;
    }
    else {
        std::cout << "[Error: Invalid line number]" << std::endl;
    }
}

// saveFile implementation
void TextEditor::saveFile() {
    std::ofstream file(filename); // Opens the file for writing (overwrites existing)
    if (file.is_open()) {
        for (const std::string& line : lines) {
            file << line << std::endl; // Write each line from vector to file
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