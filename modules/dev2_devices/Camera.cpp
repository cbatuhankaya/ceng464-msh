#include "Camera.h"
#include <sstream>

Camera::Camera(const std::string& name,
               bool motionDetection,
               int fps,
               bool nightVision)
    : Device(name, DEV_CAMERA, true, false), // Senaryo 12: Camera varsayilan ON
      motionDetection_(motionDetection),
      fps_(fps > 0 ? fps : 24),
      nightVision_(nightVision) {
}

Camera::Camera(const Camera& other)
    : Device(other),
      motionDetection_(other.motionDetection_),
      fps_(other.fps_),
      nightVision_(other.nightVision_) {
}

Camera& Camera::operator=(const Camera& other) {
    if (this != &other) {
        Device::operator=(other);
        motionDetection_ = other.motionDetection_;
        fps_ = other.fps_;
        nightVision_ = other.nightVision_;
    }
    return *this;
}

Camera::~Camera() {
}

bool Camera::isMotionDetectionEnabled() const {
    return motionDetection_;
}

void Camera::setMotionDetection(bool enabled) {
    motionDetection_ = enabled;
}

int Camera::getFps() const {
    return fps_;
}

void Camera::setFps(int fps) {
    if (fps > 0) {
        fps_ = fps;
    }
}

bool Camera::hasNightVision() const {
    return nightVision_;
}

void Camera::setNightVision(bool enabled) {
    nightVision_ = enabled;
}

std::string Camera::getStatusString() const {
    std::ostringstream oss;
    oss << Device::getStatusString()
        << " | Motion: " << (motionDetection_ ? "ON" : "OFF")
        << ", FPS: " << fps_
        << ", NightVision: " << (nightVision_ ? "Yes" : "No");
    return oss.str();
}

IDevice* Camera::clone() const {
    return new Camera(*this);
}
