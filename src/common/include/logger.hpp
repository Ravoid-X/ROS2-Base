#ifndef COMMON_LOGGER_HPP_
#define COMMON_LOGGER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <string>

namespace common {

/**
 * @brief A simple wrapper around ROS 2 logging to standardize output format.
 */
class Logger {
public:
    static void Info(const std::string& msg);
    static void Warn(const std::string& msg);
    static void Error(const std::string& msg);
};

} // namespace common
#endif // COMMON_LOGGER_HPP_