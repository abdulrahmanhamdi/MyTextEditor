#include "TextEditor.h"   // Import our TextEditor class
#include <limits>         // For clearing input buffer

// Function to display the menu
void showMenu() {
    std::cout << "\n--- Simple Text Editor ---" << std::endl;
    std::cout << "1. Display File" << std::endl;
    std::cout << "2. Add New Line" << std::endl;
    std::cout << "3. Delete Line" << std::endl;
    std::cout << "4. Edit Line" << std::endl;     // New option
    std::cout << "5. Save File" << std::endl;     // Shifted from case 4
    std::cout << "6. Exit" << std::endl;          // Exit is now case 6
    std::cout << "Enter your choice: ";
}

int main() {
    std::string filename;
    std::cout << "Enter filename (e.g., myFile.txt): ";
    std::getline(std::cin, filename);

    TextEditor editor(filename); // Create the editor object

    int choice;
    std::string buffer; // For reading text input

    do {
        showMenu();

        // Read the user choice safely
        while (!(std::cin >> choice)) {
            std::cout << "[Invalid input. Please enter a number]" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            showMenu();
        }

        // Clear newline leftover from std::cin
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {

        case 1:
            editor.display();
            break;

        case 2:
            std::cout << "Enter new line: ";
            std::getline(std::cin, buffer);
            editor.addLine(buffer);
            break;

        case 3: {
            int lineNum;
            std::cout << "Enter line number to delete: ";
            while (!(std::cin >> lineNum)) {
                std::cout << "[Invalid input. Please enter a number]" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter line number to delete: ";
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            editor.deleteLine(lineNum);
            break;
        }

        case 4: {
            int lineNum;
            std::cout << "Enter line number to edit: ";
            while (!(std::cin >> lineNum)) {
                std::cout << "[Invalid input. Please enter a number]" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter line number to edit: ";
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter the new text: ";
            std::getline(std::cin, buffer);

            editor.editLine(lineNum, buffer);
            break;
        }

        case 5:
            editor.saveFile();
            break;

        case 6: {
            std::cout << "Save before exiting? (y/n): ";
            char saveChoice;
            std::cin >> saveChoice;

            if (saveChoice == 'y' || saveChoice == 'Y') {
                editor.saveFile();
            }

            std::cout << "Goodbye!" << std::endl;
            break;
        }

        default:
            std::cout << "[Invalid choice, please try again]" << std::endl;
        }

    } while (choice != 6); // Exit on 6

    return 0;
}
