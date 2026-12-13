#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>

#include "log_analyzer.hpp"

Arguments parseArguments(int argc, char* argv[]) {
    if (argc > 3) {
        throw std::invalid_argument("too many arguments");
    }
    if (argc < 2) {
        throw std::invalid_argument("missing argument");
    }

    Arguments args;
    args.path = argv[1];
    if (args.path == "--help" && argc != 2) {
        throw std::invalid_argument("unknown command: --help need no arguments");
    }

    if (argc == 3) {
        args.filter = parseLogLevel(argv[2]);
    }

    return args;
}

bool printHelp() {
    std::ifstream helpFile("src/--help.txt");
    if (!helpFile.is_open()) {
        std::cerr << "failed to open help.txt\n";
        return false;
    }

    std::string line;
    while (std::getline(helpFile, line)) {
        std::cout << line << '\n';
    }
    return true;
}

std::string logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO:
        return "INFO";
        case LogLevel::WARNING:
        return "WARNING";
        case LogLevel::ERROR:
        return "ERROR";
        case LogLevel::UNKNOWN:
        return "UNKNOWN";
    }
    throw std::invalid_argument("invalid log level");
}

LogLevel parseLogLevel(const std::string& filter) {
    if (filter == "INFO") {
        return LogLevel::INFO;
    } else if (filter == "WARNING") {
        return LogLevel::WARNING;
    } else if (filter == "ERROR") {
        return LogLevel::ERROR;
    } else if (filter == "UNKNOWN") {
        return LogLevel::UNKNOWN;
    }
    throw std::invalid_argument("unknown log level: " + filter);
}

bool loadLogs(
    const std::string& path,
    std::unordered_map<LogLevel, std::vector<std::string>>& messages
) {
    if (!std::filesystem::exists(path)) {
        std::cerr << "path not exist: " << path <<'\n';
        return false;
    }
    
    if (!std::filesystem::is_regular_file(path)) {
        std::cerr << path << " is not a regular file\n";
        return false;
    }
    
    std::ifstream logs(path);
    if (!logs.is_open()) {
        return false;
    }
    return processLogs(logs, messages);
}

bool processLogs(
    std::istream& input,
    std::unordered_map<LogLevel, std::vector<std::string>>& messages
) {
    std::string line, inside;
    std::size_t s, e, len;
    while (std::getline(input, line)) {
        if (line.find_first_not_of(" \t\n\r\f\v") == std::string::npos) continue;
        s = line.find('[');
        e = line.find(']');
        if (s != std::string::npos && e != std::string::npos && s < e) {
            len = e - s - 1;
            inside = line.substr(s + 1, len);
            if (inside == "INFO") {
                messages[LogLevel::INFO].push_back(line);
            } else if (inside == "WARNING") {
                messages[LogLevel::WARNING].push_back(line);
            } else if (inside == "ERROR") {
                messages[LogLevel::ERROR].push_back(line);
            } else {
                messages[LogLevel::UNKNOWN].push_back(line);
            }
        } else {
            messages[LogLevel::UNKNOWN].push_back(line);
        }
    }
    return !input.bad();
}

void output(const std::vector<std::string>& v) {
    for (const auto& s : v) {
        std::cout << s << '\n';
    }
}