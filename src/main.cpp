#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>
#include <thread>

#include "functions/HandTracker.h"
#include "functions/GestureDetector.h"
#include "functions/WindowManager.h"

class GestureWindowController {
private:
    HandTracker handTracker_;
    GestureDetector gestureDetector_;
    WindowManager windowManager_;

    bool isGrabbing_;
    Window grabbedWindow_;
    GestureState lastGesture_;

public:
    GestureWindowController() : isGrabbing_(false), grabbedWindow_(0) {}

    bool initialize() {
        if (!handTracker_.initialize("models/palm_detection.onnx",
                                   "models/hand_landmark.onnx",
                                   "models/face_detector.onnx")) {
            std::cerr << "Failed to initialize hand tracker" << std::endl;
            return false;
        }

        if (!windowManager_.initialize()) {
            std::cerr << "Failed to initialize window manager" << std::endl;
            return false;
        }

        return true;
    }

    void processFrame(const cv::Mat& frame) {
        std::vector<HandLandmarks> hands;
        FaceInfo face;

        // Detect hands and face
        if (!handTracker_.detectHands(frame, hands) || hands.empty()) {
            return;
        }

        if (!handTracker_.detectFace(frame, face)) {
            return;
        }

        // Process primary hand (closest to center or highest confidence)
        HandLandmarks primaryHand = hands[0];

        // Determine gesture and hand side
        GestureState currentGesture;
        currentGesture.gesture = gestureDetector_.classifyGesture(primaryHand);
        currentGesture.side = gestureDetector_.determineHandSide(primaryHand, face);
        currentGesture.handCenter = cv::Point2f(
            primaryHand.boundingBox.x + primaryHand.boundingBox.width / 2,
            primaryHand.boundingBox.y + primaryHand.boundingBox.height / 2
        );

        handleGesture(currentGesture);
        lastGesture_ = currentGesture;
    }

    void handleGesture(const GestureState& gesture) {
        if (gesture.gesture == GestureType::CLOSED_FIST && !isGrabbing_) {
            // Start grabbing - select window based on hand side
            startGrabbing(gesture.side);
        } else if (isGrabbing_ && gesture.gesture != GestureType::CLOSED_FIST) {
            // Release and move window based on pointing direction
            if (gesture.gesture == GestureType::POINTING_LEFT ||
                gesture.gesture == GestureType::POINTING_RIGHT ||
                gesture.gesture == GestureType::POINTING_UP ||
                gesture.gesture == GestureType::POINTING_DOWN) {
                moveGrabbedWindow(gesture);
            }
            stopGrabbing();
        }
    }

    void startGrabbing(HandSide side) {
        auto windows = windowManager_.getVisibleWindows();
        if (windows.empty()) return;

        // Simple heuristic: grab active window or first window
        // You can enhance this to select window based on position relative to hand
        grabbedWindow_ = windowManager_.getActiveWindow();
        isGrabbing_ = true;

        std::cout << "Grabbing window with " <<
                    (side == HandSide::LEFT ? "left" : "right") << " hand" << std::endl;
    }

    void moveGrabbedWindow(const GestureState& gesture) {
        if (grabbedWindow_ == 0) return;

        // Get screen dimensions
        Display* display = XOpenDisplay(nullptr);
        Screen* screen = DefaultScreenOfDisplay(display);
        int screenWidth = WidthOfScreen(screen);
        int screenHeight = HeightOfScreen(screen);
        XCloseDisplay(display);

        int newX = 0, newY = 0;

        switch (gesture.gesture) {
            case GestureType::POINTING_LEFT:
                newX = 0;
                newY = screenHeight / 4;
                break;
            case GestureType::POINTING_RIGHT:
                newX = screenWidth / 2;
                newY = screenHeight / 4;
                break;
            case GestureType::POINTING_UP:
                newX = screenWidth / 4;
                newY = 0;
                break;
            case GestureType::POINTING_DOWN:
                newX = screenWidth / 4;
                newY = screenHeight / 2;
                break;
            default:
                return;
        }

        windowManager_.moveWindow(grabbedWindow_, newX, newY);
        std::cout << "Moving window to (" << newX << ", " << newY << ")" << std::endl;
    }

    void stopGrabbing() {
        isGrabbing_ = false;
        grabbedWindow_ = 0;
        std::cout << "Released window" << std::endl;
    }
};

int main() {
    GestureWindowController controller;

    if (!controller.initialize()) {
        std::cerr << "Failed to initialize controller" << std::endl;
        return -1;
    }

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Cannot open camera" << std::endl;
        return -1;
    }

    cv::Mat frame;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        controller.processFrame(frame);

        // Display frame (optional, for debugging)
        cv::imshow("Gesture Control", frame);
        if (cv::waitKey(1) & 0xFF == 27) break; // ESC key

        // Small delay to prevent excessive CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(33)); // ~30 FPS
    }

    return 0;
}
