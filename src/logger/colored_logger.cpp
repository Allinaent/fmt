#include "colored_logger.h"

std::string ColoredLogger::colorize(LogColor color, const std::string& text) {
    int color_code = static_cast<int>(color);
    return fmt::format("\033[{}m{}\033[0m", color_code, text);
}

std::string ColoredLogger::level_prefix(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}

LogColor ColoredLogger::level_to_color(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return LogColor::BLUE;    // DEBUG对应青色
        case LogLevel::INFO:    return LogColor::GREEN;   // INFO对应绿色
        case LogLevel::WARNING: return LogColor::YELLOW;  // WARNING对应黄色
        case LogLevel::ERROR:   return LogColor::RED;     // ERROR对应红色
        default:                return LogColor::RESET;
    }
}

bool ColoredLogger::should_log(LogLevel level) {
    return static_cast<int>(level) >= static_cast<int>(m_min_level);
}

std::string ColoredLogger::get_current_time() {
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

ColoredLogger::ColoredLogger(const std::string& name, LogLevel level)
    : m_module_name(name), m_min_level(level) {}

void ColoredLogger::set_min_level(LogLevel level) {
    m_min_level = level;
}
