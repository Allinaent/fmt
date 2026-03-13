#include "src/logger/colored_logger.h"

int main() {
    ColoredLogger logger("MyApp", LogLevel::DEBUG);
    
    logger.debug("Debug message with arg: {}", 42);
    logger.info("Info message: {}", "hello");
    logger.warn("Warning: {} warnings found", 5);
    logger.error("Error! Code: {}", 123);
    
    std::cout << "\n--- Testing level filter (set to WARNING) ---\n";
    logger.set_min_level(LogLevel::WARNING);
    logger.debug("This should not appear");
    logger.info("This should not appear either");
    logger.warn("This warning should appear");
    logger.error("This error should appear");
    
    return 0;
}
