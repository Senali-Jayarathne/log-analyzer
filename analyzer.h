#ifndef ANALYZER_H
#define ANALYZER_H

#include <string>
#include <vector>

struct LogEntry {
    std::string timestamp;
    std::string level;      // INFO, WARNING, ERROR
    std::string message;
};

std::vector<LogEntry> loadLog(const std::string& filename);
void showSummary(const std::vector<LogEntry>& entries);
void showErrors(const std::vector<LogEntry>& entries);
void searchKeyword(const std::vector<LogEntry>& entries);

#endif