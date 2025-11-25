#include "TextEditor.h"
#include <limits>

// Function to display the menu
void showMenu() {
    std::cout << "\n--- Simple Text Editor ---" << std::endl;
    std::cout << "1. Display File" << std::endl;
    std::cout << "2. Add New Line" << std::endl;
    std::cout << "3. Delete Line" << std::endl;
    std::cout << "4. Edit Line" << std::endl;
    std::cout << "5. Search Text" << std::endl;
    std::cout << "6. Save File" << std::endl;
    std::cout << "7. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

int main() {
    std::string filename;
    std::cout << "Enter filename (e.g., myFile.txt): ";
    std::getline(std::cin, filename);

    TextEditor editor(filename);

    int choice;
    std::string buffer;

    do {
        showMenu();

        while (!(std::cin >> choice)) {
            std::cout << "[Invalid input. Please enter a number]" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            showMenu();
        }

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

        case 5: {
            std::cout << "Enter text to search for: ";
            std::getline(std::cin, buffer);
            editor.search(buffer);
            break;
        }

        case 6:
            editor.saveFile();
            break;

        case 7: {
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

    } while (choice != 7);

    return 0;
}
