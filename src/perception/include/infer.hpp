#ifndef PERCEPTION_INFER_HPP_
#define PERCEPTION_INFER_HPP_

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>
#include <memory>

// Define a struct for detection results
struct Detection {
    int class_id;
    float confidence;
    cv::Rect box;
};

class Infer {
public:
    Infer();
    ~Infer();

    /**
     * @brief Load the TensorRT engine file.
     * @param engine_path Path to the .engine file.
     * @return True if successful.
     */
    bool load_engine(const std::string& engine_path);

    /**
     * @brief Run inference on an image.
     * @param input_image OpenCV matrix (from camera).
     * @return Vector of detections.
     */
    std::vector<Detection> run_inference(const cv::Mat& input_image);

private:
    // Pointers for TensorRT runtime (using void* to avoid header dependencies here)
    void* runtime_ = nullptr;
    void* engine_ = nullptr;
    void* context_ = nullptr;
};

#endif // PERCEPTION_INFER_HPP_