#ifndef LOG_ANALYZER_HPP
#define LOG_ANALYZER_HPP

#include <string>
#include <unordered_map>
#include <vector>
#include <istream>
#include <optional>


enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
    UNKNOWN
};
std::string logLevelToString(LogLevel level);
LogLevel parseLogLevel(const std::string& filter);

struct Arguments {
    std::string path;
    std::optional<LogLevel> filter;
};
Arguments parseArguments(int argc, char* argv[]);

bool printHelp();
bool loadLogs(
    const std::string& p,
    std::unordered_map<LogLevel, std::vector<std::string>>& messages
);
bool processLogs(
    std::istream& input,
    std::unordered_map<LogLevel, std::vector<std::string>>& messages
);
void output(const std::vector<std::string>& v);

#endif