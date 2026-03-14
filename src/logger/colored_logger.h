#ifndef FMT_COLORED_LOGGER_H_
#define FMT_COLORED_LOGGER_H_

#include <fmt/format.h>
#include <fmt/chrono.h>
#include <string>
#include <chrono>

enum class LogColor { RESET=0, RED=31, GREEN=32, YELLOW=33, BLUE=34 };

enum class LogLevel { DEBUG, INFO, WARNING, ERROR };

class ColoredLogger {
private:
    std::string m_module_name;
    LogLevel m_min_level;

    void log(LogLevel level, const std::string& message);

public:
    ColoredLogger(const std::string& name, LogLevel level = LogLevel::INFO);

    template<typename... Args>
    void debug(const std::string& fmt, Args&&... args);

    template<typename... Args>
    void info(const std::string& fmt, Args&&... args);

    template<typename... Args>
    void warn(const std::string& fmt, Args&&... args);

    template<typename... Args>
    void error(const std::string& fmt, Args&&... args);

    void set_min_level(LogLevel level);
};

std::string colorize(LogColor color, const std::string& text);
std::string level_prefix(LogLevel level);

template<typename... Args>
void ColoredLogger::debug(const std::string& fmt, Args&&... args) {
    if (m_min_level <= LogLevel::DEBUG) {
        log(LogLevel::DEBUG, fmt::format(fmt, std::forward<Args>(args)...));
    }
}

template<typename... Args>
void ColoredLogger::info(const std::string& fmt, Args&&... args) {
    if (m_min_level <= LogLevel::INFO) {
        log(LogLevel::INFO, fmt::format(fmt, std::forward<Args>(args)...));
    }
}

template<typename... Args>
void ColoredLogger::warn(const std::string& fmt, Args&&... args) {
    if (m_min_level <= LogLevel::WARNING) {
        log(LogLevel::WARNING, fmt::format(fmt, std::forward<Args>(args)...));
    }
}

template<typename... Args>
void ColoredLogger::error(const std::string& fmt, Args&&... args) {
    if (m_min_level <= LogLevel::ERROR) {
        log(LogLevel::ERROR, fmt::format(fmt, std::forward<Args>(args)...));
    }
}

#endif
