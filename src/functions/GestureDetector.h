#ifndef GESTURE_DETECTOR_H
#define GESTURE_DETECTOR_H

#include "HandTracker.h"
#include <opencv2/opencv.hpp>

enum class HandSide {
    LEFT,
    RIGHT,
    UNKNOWN
};

enum class GestureType {
    OPEN_HAND,
    CLOSE_FIST,
    POINTING_LEFT,
    POINTING_RIGHT,
    POINTING_UP,
    POINTING_DOWN,
    UNKNOWN
};

struct GestureState {
    GestureType gesture;
    HandSide side;
    cv::Point2f handCenter;
    float confidence;
};

class GestureDetector {
public:
    GestureDetector();

    GestureType classifyGesture(const HandLandmarks& hand);
    HandSide classifyHandSide(const HandLandmarks& hand, const FaceInfo& face);
    bool isGrabGesture(const GestureState& current, const GestureState& previous);
    cv::Point2f getPointingDirection(const GestureState& current);

private:
    float calculateFingerDistance(const HandLandmarks& hand, int fingertip, int mcp);

    bool isFingerExtended(const HandLandmarks& hand, int finger, int pip);

    float calculateAngle(cv::Point2f a, cv::Point2f b, cv::Point2f c);
};

#endif