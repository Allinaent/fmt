#ifndef COLORED_LOGGER_H_
#define COLORED_LOGGER_H_

#include <string>
#include <iostream>
#include <ctime>
#include "fmt/format.h"

enum class LogColor { RESET=0, RED=31, GREEN=32, YELLOW=33, BLUE=34 };
enum class LogLevel { DEBUG, INFO, WARNING, ERROR };

class ColoredLogger {
private:
std::string m_module_name;
LogLevel m_min_level;
public:
ColoredLogger(const std::string& name, LogLevel level = LogLevel::INFO);
template<typename... Args> void debug(const std::string& fmt, Args&&... args);
template<typename... Args> void info(const std::string& fmt, Args&&... args);
template<typename... Args> void warn(const std::string& fmt, Args&&... args);
template<typename... Args> void error(const std::string& fmt, Args&&... args);
void set_min_level(LogLevel level);
private:
template<typename... Args> void log(LogLevel level, const std::string& fmt, Args&&... args);
};

std::string colorize(LogColor color, const std::string& text);
std::string level_prefix(LogLevel level);

template<typename... Args>
void ColoredLogger::debug(const std::string& fmt, Args&&... args) {
    log(LogLevel::DEBUG, fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void ColoredLogger::info(const std::string& fmt, Args&&... args) {
    log(LogLevel::INFO, fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void ColoredLogger::warn(const std::string& fmt, Args&&... args) {
    log(LogLevel::WARNING, fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void ColoredLogger::error(const std::string& fmt, Args&&... args) {
    log(LogLevel::ERROR, fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void ColoredLogger::log(LogLevel level, const std::string& fmt, Args&&... args) {
    if (level < m_min_level) return;
    
    LogColor msg_color;
    switch (level) {
        case LogLevel::DEBUG: msg_color = static_cast<LogColor>(36); break;
        case LogLevel::INFO: msg_color = LogColor::GREEN; break;
        case LogLevel::WARNING: msg_color = LogColor::YELLOW; break;
        case LogLevel::ERROR: msg_color = LogColor::RED; break;
        default: msg_color = LogColor::RESET;
    }
    
    std::time_t now = std::time(nullptr);
    std::tm tm = *std::localtime(&now);
    std::string time_str = fmt::format("{:04d}-{:02d}-{:02d} {:02d}:{:02d}:{:02d}",
        tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
        tm.tm_hour, tm.tm_min, tm.tm_sec);
    
    std::string message = fmt::format(fmt::runtime(fmt), std::forward<Args>(args)...);
    std::string colored_msg = colorize(msg_color, message);
    std::string output = fmt::format("[{}] [{}] [{}] {}\n",
        time_str, m_module_name, level_prefix(level), colored_msg);
    std::cout << output;
}

#endif
