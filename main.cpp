#include "analyzer.h"
#include <iostream>
#include <vector>
#include <limits>

int main() {
    std::string filename = "sample.log";
    std::vector<LogEntry> entries = loadLog(filename);

    if (entries.empty()) {
        std::cout << "No entries loaded. Check sample.log exists.\n";
        return 1;
    }

    std::cout << "Loaded " << entries.size() << " entries from " << filename << "\n";

    int choice;

    while (true) {
        std::cout << "\n=== Log Analyzer ===\n";
        std::cout << "1. Show summary\n";
        std::cout << "2. Show all errors\n";
        std::cout << "3. Search keyword\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (choice == 1) {
            showSummary(entries);
        } else if (choice == 2) {
            showErrors(entries);
        } else if (choice == 3) {
            searchKeyword(entries);
        } else if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}