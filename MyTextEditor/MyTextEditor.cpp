#include "TextEditor.h" // Import our class
#include <limits> // For clearing input buffer

// Function to display the user menu
void showMenu() {
    std::cout << "\n--- Simple Text Editor ---" << std::endl;
    std::cout << "1. Display File" << std::endl;
    std::cout << "2. Add New Line" << std::endl;
    std::cout << "3. Delete Line" << std::endl;
    std::cout << "4. Save File" << std::endl;
    std::cout << "5. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

int main() {
    std::string filename;
    std::cout << "Enter filename (e.g., myFile.txt): ";
    std::getline(std::cin, filename);

    TextEditor editor(filename); // Create an editor object

    int choice;
    std::string buffer; // To read text lines

    do {
        showMenu();

        // Read choice safely
        while (!(std::cin >> choice)) {
            std::cout << "[Invalid input. Please enter a number]" << std::endl;
            std::cin.clear(); // Clear error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard bad input
            showMenu();
        }

        // Clear the newline character left by std::cin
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
        case 3:
            int lineNum;
            std::cout << "Enter line number to delete: ";
            while (!(std::cin >> lineNum)) {
                std::cout << "[Invalid input. Please enter a number]" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter line number to delete: ";
            }
            // Clear newline after reading the number
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            editor.deleteLine(lineNum);
            break;
        case 4:
            editor.saveFile();
            break;
        case 5:
            std::cout << "Save before exiting? (y/n): ";
            char saveChoice;
            std::cin >> saveChoice;
            if (saveChoice == 'y' || saveChoice == 'Y') {
                editor.saveFile();
            }
            std::cout << "Goodbye!" << std::endl;
            break;
        default:
            std::cout << "[Invalid choice, please try again]" << std::endl;
        }
    } while (choice != 5);

    return 0;
}