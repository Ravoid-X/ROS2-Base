#include "algorithm/manual_astar.hpp"
#include <iostream>

bool ManualAStar::make_plan(const geometry_msgs::msg::Point& start,
                            const geometry_msgs::msg::Point& goal,
                            std::vector<geometry_msgs::msg::Point>& path_out) {
    // Simple straight line interpolation for "manual" demo
    // In real implementation, this would be the A* grid search loop
    
    path_out.push_back(start);
    geometry_msgs::msg::Point mid;
    mid.x = (start.x + goal.x) / 2.0;
    mid.y = (start.y + goal.y) / 2.0;
    mid.z = (start.z + goal.z) / 2.0;
    path_out.push_back(mid);
    path_out.push_back(goal);
    
    return true;
}