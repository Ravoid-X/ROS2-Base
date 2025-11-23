#ifndef MANUAL_ASTAR_HPP_
#define MANUAL_ASTAR_HPP_

#include "planner_base.hpp"

class ManualAStar : public PlannerBase {
public:
    bool make_plan(const geometry_msgs::msg::Point& start,
                   const geometry_msgs::msg::Point& goal,
                   std::vector<geometry_msgs::msg::Point>& path_out) override;
};

#endif