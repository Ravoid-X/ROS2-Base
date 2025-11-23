#ifndef OMPL_ADAPTER_HPP_
#define OMPL_ADAPTER_HPP_

#include "planner_base.hpp"
#include <ompl/geometric/SimpleSetup.h>
#include <ompl/base/spaces/RealVectorStateSpace.h>

class OmplAdapter : public PlannerBase {
public:
    OmplAdapter();
    bool make_plan(const geometry_msgs::msg::Point& start,
                   const geometry_msgs::msg::Point& goal,
                   std::vector<geometry_msgs::msg::Point>& path_out) override;
private:
    ompl::base::StateSpacePtr space_;
    ompl::geometric::SimpleSetupPtr simple_setup_;
    bool isStateValid(const ompl::base::State *state);
};

#endif