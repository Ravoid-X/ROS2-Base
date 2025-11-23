#include "detector_node.hpp"

DetectorNode::DetectorNode() : Node("detector_node") {
    // Declare parameters
    this->declare_parameter("model_path", "");
    this->declare_parameter("confidence_threshold", 0.5);
    this->declare_parameter("input_topic", "/camera/image_raw");

    // Get parameters
    model_path_ = this->get_parameter("model_path").as_string();
    conf_thres_ = this->get_parameter("confidence_threshold").as_double();
    std::string topic = this->get_parameter("input_topic").as_string();

    // Initialize Inference Engine
    infer_engine_ = std::make_unique<Infer>();
    if(!infer_engine_->load_engine(model_path_)) {
        RCLCPP_ERROR(this->get_logger(), "Failed to load TRT Engine!");
    }

    // QoS Best Effort for video
    target_pub_ = this->create_publisher<interfaces::msg::TargetInfo>("perception/target", 10);
    img_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
        topic, rclcpp::SensorDataQoS(), 
        std::bind(&DetectorNode::image_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "Detector Node Initialized.");
}

void DetectorNode::image_callback(const sensor_msgs::msg::Image::SharedPtr msg) {
    try {
        cv::Mat frame = cv_bridge::toCvCopy(msg, "bgr8")->image;
        
        auto results = infer_engine_->run_inference(frame);

        for(const auto& det : results) {
            if(det.confidence > conf_thres_) {
                interfaces::msg::TargetInfo info;
                info.header = msg->header;
                info.class_name = "target"; // Map ID to string
                info.confidence = det.confidence;
                // Simple pixel-to-metric estimation (placeholder logic)
                info.x = (det.box.x + det.box.width/2.0) - (frame.cols/2.0); 
                info.y = (det.box.y + det.box.height/2.0) - (frame.rows/2.0);
                info.z = 5.0; // Assume 5m depth for now
                
                target_pub_->publish(info);
            }
        }
    } catch (cv_bridge::Exception& e) {
        RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
    }
}

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DetectorNode>());
    rclcpp::shutdown();
    return 0;
}