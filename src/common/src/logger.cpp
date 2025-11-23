#include "logger.hpp"

namespace common {

// Using a static logger attached to a "Common" name
static rclcpp::Logger get_logger() {
    return rclcpp::get_logger("ProjectCommon");
}

void Logger::Info(const std::string& msg) {
    RCLCPP_INFO(get_logger(), "%s", msg.c_str());
}

void Logger::Warn(const std::string& msg) {
    RCLCPP_WARN(get_logger(), "%s", msg.c_str());
}

void Logger::Error(const std::string& msg) {
    RCLCPP_ERROR(get_logger(), "%s", msg.c_str());
}

} // namespace common