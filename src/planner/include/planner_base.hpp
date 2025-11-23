#ifndef PLANNER_BASE_HPP_
#define PLANNER_BASE_HPP_

#include <vector>
#include <geometry_msgs/msg/point.hpp>

// Abstract base class for Strategy Pattern
class PlannerBase {
public:
    virtual ~PlannerBase() = default;

    /**
     * @brief Pure virtual function to calculate path
     */
    virtual bool make_plan(
        const geometry_msgs::msg::Point& start,
        const geometry_msgs::msg::Point& goal,
        std::vector<geometry_msgs::msg::Point>& path_out) = 0;
};

#endif // PLANNER_BASE_HPP_