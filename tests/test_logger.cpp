#include <cassert>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <string>

#include "log_analyzer.hpp"

int main() {
    // parseLogLevel() tests ----------------------

    auto info = parseLogLevel("INFO");
    auto warning = parseLogLevel("WARNING");
    auto error = parseLogLevel("ERROR");
    auto unknown = parseLogLevel("UNKNOWN");
    auto eRror = parseLogLevel("ERROR");
    
    assert(LogLevel::INFO == info);
    assert(LogLevel::WARNING == warning);
    assert(LogLevel::ERROR == error);
    assert(LogLevel::UNKNOWN == unknown);
    assert(LogLevel::ERROR == eRror);
    
    bool exception_thrown = false;

    try {
        parseLogLevel("  ");
    } catch (const std::invalid_argument& e) {
        exception_thrown = true;
    }
    assert(exception_thrown);

    exception_thrown = false;
    try {
        parseLogLevel("ghbdtn");
    } catch (const std::invalid_argument& e) {
        exception_thrown = true;
    }
    assert(exception_thrown);

    // processLogs() tests -------------------------

    std::istringstream input(
        "2026-12-13 [INFO] Started\n"
        "2026-12-13 [WARNING] Low memory\n"
        "2026-12-13 [ERROR] Failed\n"
        "2026-12-13 [DEBUG] Debug message\n"
    );
    std::unordered_map<LogLevel, std::vector<std::string>> messages;

    assert(processLogs(input, messages));

    assert(messages.size() == 4);
    for (const auto& [key, vector] : messages) {
        assert(vector.size() == 1);
    }

    std::istringstream empty_input;
    std::unordered_map<LogLevel, std::vector<std::string>> messages_empty;

    assert(processLogs(empty_input, messages_empty));
    assert(messages_empty.empty());

    std::istringstream malformed("This is not a valid log\n");
    std::unordered_map<LogLevel, std::vector<std::string>> messages_unknown;

    assert(processLogs(malformed, messages_unknown));
    assert(messages_unknown.size() == 1);
    assert(messages_unknown.at(LogLevel::UNKNOWN).size() == 1);

    std::istringstream whitespace("\n   \t  \n");
    std::unordered_map<LogLevel, std::vector<std::string>> messages_space;

    assert(processLogs(whitespace, messages_space));
    assert(messages_space.empty());

    std::istringstream unknown_level(
        "2026-12-13 [DEBUG] Debug message\n"
    );
    std::unordered_map<LogLevel, std::vector<std::string>> messages_1;

    assert(processLogs(unknown_level, messages_1));
    assert(messages_1.at(LogLevel::UNKNOWN).size() == 1);

    // loadLogs() tests------------------------

    std::unordered_map<LogLevel, std::vector<std::string>> messages_2;

    assert(loadLogs("logs/sample.log", messages_2));
    assert(!messages_2.empty());

    std::unordered_map<LogLevel, std::vector<std::string>> messages_3;

    assert(!loadLogs("logs/does_not_exist.log", messages_3));
    assert(messages_3.empty());

    assert(!loadLogs("logs", messages_3));
}