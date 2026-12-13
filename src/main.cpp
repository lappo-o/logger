#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <istream>
#include <stdexcept>
#include <fstream>

#include "log_analyzer.hpp"

int main(int argc, char* argv[]) try { 
    Arguments args;
    args = parseArguments(argc, argv);

    if (args.path == "--help") {
        if (!printHelp()) {
            return 1;
        }
        return 0;
    }

    std::unordered_map<LogLevel, std::vector<std::string>> messages;
    if (!loadLogs(args.path, messages)) {
        std::cerr << "failed to open file: " << args.path << '\n';
        return 1;
    }

    if (args.filter) {
        auto level = args.filter.value();
        auto it = messages.find(level);
        if (it != messages.end()) {
            std::cout << logLevelToString(level) << ": " << it->second.size() << '\n';
            output(it->second);
        } else {
            std::cout << logLevelToString(level) << ": 0" << '\n';
        }
    } else {
        for (const auto& [key, value] : messages) {
            std::cout << logLevelToString(key) << ": " << value.size() << '\n';
        }
    }

    std::size_t count{};
    for (const auto& [_, value] : messages) {
        count += value.size();
    }
    std::cout << "number of logs: " << count << '\n'; 

    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}