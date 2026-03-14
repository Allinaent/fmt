#pragma once

#include <fmt/format.h>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

enum class LogColor { RESET=0, RED=31, GREEN=32, YELLOW=33, BLUE=34 };
enum class LogLevel { DEBUG, INFO, WARNING, ERROR };

class ColoredLogger {
private:
    std::string m_module_name;
    LogLevel m_min_level;

    std::string colorize(LogColor color, const std::string& text);
    std::string level_prefix(LogLevel level);
    LogColor level_to_color(LogLevel level);
    bool should_log(LogLevel level);
    std::string get_current_time();

public:
    ColoredLogger(const std::string& name, LogLevel level = LogLevel::INFO);

    template<typename... Args>
    void debug(const std::string& fmt_str, Args&&... args) {
        if (!should_log(LogLevel::DEBUG)) return;
        std::string message = fmt::format(fmt_str, std::forward<Args>(args)...);
        std::string colored_msg = colorize(level_to_color(LogLevel::DEBUG), message);
        fmt::print("{} [{}] [{}] {}\n",
            get_current_time(),
            m_module_name,
            level_prefix(LogLevel::DEBUG),
            colored_msg);
    }

    template<typename... Args>
    void info(const std::string& fmt_str, Args&&... args) {
        if (!should_log(LogLevel::INFO)) return;
        std::string message = fmt::format(fmt_str, std::forward<Args>(args)...);
        std::string colored_msg = colorize(level_to_color(LogLevel::INFO), message);
        fmt::print("{} [{}] [{}] {}\n",
            get_current_time(),
            m_module_name,
            level_prefix(LogLevel::INFO),
            colored_msg);
    }

    template<typename... Args>
    void warn(const std::string& fmt_str, Args&&... args) {
        if (!should_log(LogLevel::WARNING)) return;
        std::string message = fmt::format(fmt_str, std::forward<Args>(args)...);
        std::string colored_msg = colorize(level_to_color(LogLevel::WARNING), message);
        fmt::print("{} [{}] [{}] {}\n",
            get_current_time(),
            m_module_name,
            level_prefix(LogLevel::WARNING),
            colored_msg);
    }

    template<typename... Args>
    void error(const std::string& fmt_str, Args&&... args) {
        if (!should_log(LogLevel::ERROR)) return;
        std::string message = fmt::format(fmt_str, std::forward<Args>(args)...);
        std::string colored_msg = colorize(level_to_color(LogLevel::ERROR), message);
        fmt::print("{} [{}] [{}] {}\n",
            get_current_time(),
            m_module_name,
            level_prefix(LogLevel::ERROR),
            colored_msg);
    }

    void set_min_level(LogLevel level);
};
