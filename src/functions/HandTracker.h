#ifndef HANDTRACKER_H
#define HANDTRACKER_H

#include <opencv2/opencv.hpp>
#include <onnxruntime_c_api.h>
#include <vector>
#include <memory>
#include <onnxruntime_cxx_api.h>

struct HandLandmarks {
    std::vector<cv::Point2f> landmarks;
    float confidence;
    cv::Rect bounding_box;
};

struct FaceInfo {
    cv::Point2f center;
    cv::Rect bounding_box;
    float confidence;
};

class HandTracker {
    public:
        HandTracker();
        ~HandTracker();

    bool initialize(const std::string& palmModelPath,
                    const std::string& landmarkModelPath,
                    const std::string& faceModelPath);
    bool detectHands(const cv::Mat& frame, std::vector<HandLandmarks>& hands);
    bool detectFaces(const cv::Mat& frame, FaceInfo& face);

    private:
        std::unique_ptr<Ort::Session> palmSession_;
        std::unique_ptr<Ort::Session> landmarkSession_;
        std::unique_ptr<Ort::Session> faceSession_;
        std::unique_ptr<Ort::Env> env_;
        std::unique_ptr<Ort::SessionOptions> sessionOptions_;

        cv::Mat preprocessImage(const cv::Mat& image, cv::Size targetSize);
        std::vector<cv::Rect> detectPalms(const cv::Mat& frame);
        HandLandmarks extractHandLandmarks(const cv::Mat& frame, const cv::Rect& palmRect);
};
#endif
