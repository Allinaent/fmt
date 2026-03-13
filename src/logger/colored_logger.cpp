#include "colored_logger.h"
#include <ctime>

ColoredLogger::ColoredLogger(const std::string& name, LogLevel level)
    : m_module_name(name), m_min_level(level) {}

void ColoredLogger::set_min_level(LogLevel level) {
    m_min_level = level;
}

std::string colorize(LogColor color, const std::string& text) {
    return fmt::format("\x1b[{}m{}\x1b[0m", static_cast<int>(color), text);
}

std::string level_prefix(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}
