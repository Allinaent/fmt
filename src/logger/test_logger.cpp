#include "colored_logger.h"

int main() {
    ColoredLogger logger("TestModule", LogLevel::DEBUG);
    
    logger.debug("This is a debug message: {}", 42);
    logger.info("This is an info message");
    logger.warn("This is a warning: value = {}", 3.14);
    logger.error("This is an error message");
    
    logger.set_min_level(LogLevel::WARNING);
    logger.info("This info should NOT appear");
    logger.warn("This warning should appear");
    logger.error("This error should appear");
    
    return 0;
}
