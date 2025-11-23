#ifndef PLANNER_NODE_HPP_
#define PLANNER_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <nav_msgs/msg/path.hpp>
#include "planner_base.hpp"

class PlannerNode : public rclcpp::Node {
public:
    PlannerNode();

private:
    void goal_callback(const geometry_msgs::msg::PoseStamped::SharedPtr msg);
    
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr goal_sub_;
    rclcpp::Publisher<nav_msgs::msg::Path>::SharedPtr path_pub_;

    std::unique_ptr<PlannerBase> planner_;
    geometry_msgs::msg::Point current_pose_; // Should update via odometry
};

#endif