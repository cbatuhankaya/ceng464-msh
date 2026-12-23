#include "SmokeDetector.h"
#include <sstream>

SmokeDetector::SmokeDetector(const std::string& name,
                             double sensitivity)
    : Device(name, DEV_SMOKE_DETECTOR, true, true), // Kritik cihaz: her zaman ON, kapatilamaz
      sensitivity_(sensitivity > 0.0 ? sensitivity : 0.75),
      smokeDetected_(false) {
}

SmokeDetector::SmokeDetector(const SmokeDetector& other)
    : Device(other),
      sensitivity_(other.sensitivity_),
      smokeDetected_(other.smokeDetected_) {
}

SmokeDetector& SmokeDetector::operator=(const SmokeDetector& other) {
    if (this != &other) {
        Device::operator=(other);
        sensitivity_ = other.sensitivity_;
        smokeDetected_ = other.smokeDetected_;
    }
    return *this;
}

SmokeDetector::~SmokeDetector() {
}

double SmokeDetector::getSensitivity() const {
    return sensitivity_;
}

void SmokeDetector::setSensitivity(double sensitivity) {
    if (sensitivity > 0.0) {
        sensitivity_ = sensitivity;
    }
}

bool SmokeDetector::isSmokeDetected() const {
    return smokeDetected_;
}

void SmokeDetector::setSmokeDetected(bool detected) {
    smokeDetected_ = detected;
}

std::string SmokeDetector::getStatusString() const {
    std::ostringstream oss;
    oss << Device::getStatusString()
        << " | Sensitivity: " << sensitivity_
        << ", Smoke: " << (smokeDetected_ ? "DETECTED" : "CLEAR");
    return oss.str();
}

IDevice* SmokeDetector::clone() const {
    return new SmokeDetector(*this);
}
