#include "planner_node.hpp"
#include "algorithm/ompl_adapter.hpp"
#include "algorithm/manual_astar.hpp"

PlannerNode::PlannerNode() : Node("planner_node") {
    this->declare_parameter("planner_type", "ompl");
    std::string type = this->get_parameter("planner_type").as_string();

    // Factory logic (Strategy Pattern)
    if(type == "ompl") {
        RCLCPP_INFO(this->get_logger(), "Using OMPL Planner");
        planner_ = std::make_unique<OmplAdapter>();
    } else {
        RCLCPP_INFO(this->get_logger(), "Using Manual A* Planner");
        planner_ = std::make_unique<ManualAStar>();
    }

    // Subscribe to Goal (e.g., from Rviz or behavior tree)
    goal_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
        "goal_pose", 10, std::bind(&PlannerNode::goal_callback, this, std::placeholders::_1));
        
    path_pub_ = this->create_publisher<nav_msgs::msg::Path>("plan", 10);
}

void PlannerNode::goal_callback(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
    // Current pose hardcoded for demo. Should come from Odometry subscriber.
    current_pose_.x = 0; current_pose_.y = 0; current_pose_.z = 0;

    std::vector<geometry_msgs::msg::Point> points;
    if(planner_->make_plan(current_pose_, msg->pose.position, points)) {
        
        nav_msgs::msg::Path path_msg;
        path_msg.header.stamp = this->now();
        path_msg.header.frame_id = "map";

        for(const auto& p : points) {
            geometry_msgs::msg::PoseStamped ps;
            ps.pose.position = p;
            path_msg.poses.push_back(ps);
        }
        path_pub_->publish(path_msg);
        RCLCPP_INFO(this->get_logger(), "Path found with %zu points", points.size());
    } else {
        RCLCPP_WARN(this->get_logger(), "Path planning failed");
    }
}

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PlannerNode>());
    rclcpp::shutdown();
    return 0;
}