#ifndef PERCEPTION_DETECTOR_NODE_HPP_
#define PERCEPTION_DETECTOR_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include "interfaces/msg/target_info.hpp"
#include "infer.hpp"

class DetectorNode : public rclcpp::Node {
public:
    DetectorNode();

private:
    void image_callback(const sensor_msgs::msg::Image::SharedPtr msg);

    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr img_sub_;
    rclcpp::Publisher<interfaces::msg::TargetInfo>::SharedPtr target_pub_;
    
    std::unique_ptr<Infer> infer_engine_;
    std::string model_path_;
    double conf_thres_;
};

#endif // PERCEPTION_DETECTOR_NODE_HPP_