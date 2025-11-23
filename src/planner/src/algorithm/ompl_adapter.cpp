#include "algorithm/ompl_adapter.hpp"
#include <rclcpp/rclcpp.hpp>

namespace ob = ompl::base;
namespace og = ompl::geometric;

OmplAdapter::OmplAdapter() {
    // 1. Construct the state space (3D)
    space_ = std::make_shared<ob::RealVectorStateSpace>(3);

    // 2. Set bounds
    ob::RealVectorBounds bounds(3);
    bounds.setLow(-50); // meters
    bounds.setHigh(50);
    space_->as<ob::RealVectorStateSpace>()->setBounds(bounds);

    // 3. Simple Setup
    simple_setup_ = std::make_shared<og::SimpleSetup>(space_);
    
    // 4. Set state validity checker
    simple_setup_->setStateValidityChecker(
        [this](const ob::State* state) { return isStateValid(state); }
    );
}

bool OmplAdapter::isStateValid(const ob::State *state) {
    // TODO: Connect this to a VoxelMap or Octomap for collision checking
    // const double* pos = state->as<ob::RealVectorStateSpace::StateType>()->values;
    // return !map->checkCollision(pos[0], pos[1], pos[2]);
    return true; // Assume always valid (free space) for now
}

bool OmplAdapter::make_plan(const geometry_msgs::msg::Point& start,
                            const geometry_msgs::msg::Point& goal,
                            std::vector<geometry_msgs::msg::Point>& path_out) {
    
    // Clear previous
    simple_setup_->clear();

    ob::ScopedState<> start_state(space_);
    ob::ScopedState<> goal_state(space_);

    start_state[0] = start.x; start_state[1] = start.y; start_state[2] = start.z;
    goal_state[0] = goal.x;   goal_state[1] = goal.y;   goal_state[2] = goal.z;

    simple_setup_->setStartAndGoalStates(start_state, goal_state);

    // Solve
    ob::PlannerStatus solved = simple_setup_->solve(1.0); // 1 second timeout

    if (solved) {
        simple_setup_->simplifySolution();
        og::PathGeometric path = simple_setup_->getSolutionPath();
        path.interpolate(10); // Interpolate solution

        for (std::size_t i = 0; i < path.getStateCount(); ++i) {
            const double* vals = path.getState(i)->as<ob::RealVectorStateSpace::StateType>()->values;
            geometry_msgs::msg::Point p;
            p.x = vals[0]; p.y = vals[1]; p.z = vals[2];
            path_out.push_back(p);
        }
        return true;
    }
    return false;
}