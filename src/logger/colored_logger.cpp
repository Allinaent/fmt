#include "colored_logger.h"
#include <iostream>

std::string colorize(LogColor color, const std::string& text) {
    if (color == LogColor::RESET) {
        return text;
    }
    return fmt::format("\033[{}m{}\033[0m", static_cast<int>(color), text);
}

std::string level_prefix(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARN";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}

ColoredLogger::ColoredLogger(const std::string& name, LogLevel level)
    : m_module_name(name), m_min_level(level) {}

void ColoredLogger::set_min_level(LogLevel level) {
    m_min_level = level;
}

void ColoredLogger::log(LogLevel level, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::string time_str = fmt::format("{:%Y-%m-%d %H:%M:%S}.{:03d}", 
                                        *std::localtime(&time), ms.count());
    
    LogColor color;
    switch (level) {
        case LogLevel::DEBUG:   color = static_cast<LogColor>(36); break;
        case LogLevel::INFO:    color = LogColor::GREEN; break;
        case LogLevel::WARNING: color = LogColor::YELLOW; break;
        case LogLevel::ERROR:   color = LogColor::RED; break;
        default:                color = LogColor::RESET; break;
    }
    
    std::string colored_message = colorize(color, message);
    std::string output = fmt::format("[{}] [{}] [{}] {}", 
                                      time_str, m_module_name, 
                                      level_prefix(level), colored_message);
    
    std::cout << output << std::endl;
}
