#include "analyzer.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>

std::vector<LogEntry> loadLog(const std::string& filename) {
    std::vector<LogEntry> entries;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Error: could not open " << filename << "\n";
        return entries;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream ss(line);
        LogEntry entry;

        std::string date, time;
        ss >> date >> time >> entry.level;

        entry.timestamp = date + " " + time;

        // Everything after level is the message
        std::getline(ss, entry.message);

        // Trim leading space from message
        if (!entry.message.empty() && entry.message[0] == ' ') {
            entry.message = entry.message.substr(1);
        }

        entries.push_back(entry);
    }

    file.close();
    return entries;
}

void showSummary(const std::vector<LogEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No log entries found.\n";
        return;
    }

    int infoCount    = 0;
    int warningCount = 0;
    int errorCount   = 0;

    for (const LogEntry& e : entries) {
        if (e.level == "INFO")    infoCount++;
        if (e.level == "WARNING") warningCount++;
        if (e.level == "ERROR")   errorCount++;
    }

    std::cout << "\n--- Log Summary ---\n";
    std::cout << "Total entries : " << entries.size()  << "\n";
    std::cout << "INFO          : " << infoCount       << "\n";
    std::cout << "WARNING       : " << warningCount    << "\n";
    std::cout << "ERROR         : " << errorCount      << "\n";
    std::cout << "First entry   : " << entries.front().timestamp << "\n";
    std::cout << "Last entry    : " << entries.back().timestamp  << "\n";
    std::cout << "-------------------\n\n";
}

void showErrors(const std::vector<LogEntry>& entries) {
    std::cout << "\n--- ERROR Entries ---\n";
    bool found = false;

    for (const LogEntry& e : entries) {
        if (e.level == "ERROR") {
            std::cout << "[" << e.timestamp << "] " << e.message << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "No errors found.\n";
    }
    std::cout << "---------------------\n\n";
}

void searchKeyword(const std::vector<LogEntry>& entries) {
    std::string keyword;
    std::cout << "Enter keyword to search: ";
    std::cin.ignore();
    std::getline(std::cin, keyword);

    // Convert keyword to lowercase for case-insensitive search
    std::string keyLower = keyword;
    std::transform(keyLower.begin(), keyLower.end(), keyLower.begin(), ::tolower);

    std::cout << "\n--- Search Results for \"" << keyword << "\" ---\n";
    bool found = false;

    for (const LogEntry& e : entries) {
        std::string messageLower = e.message;
        std::transform(messageLower.begin(), messageLower.end(), messageLower.begin(), ::tolower);

        if (messageLower.find(keyLower) != std::string::npos) {
            std::cout << "[" << e.timestamp << "] [" << e.level << "] " << e.message << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "No results found.\n";
    }
    std::cout << std::string(40, '-') << "\n\n";
}