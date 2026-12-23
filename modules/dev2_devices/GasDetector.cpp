#include "GasDetector.h"
#include <sstream>

GasDetector::GasDetector(const std::string& name,
                         double sensitivity)
    : Device(name, DEV_GAS_DETECTOR, true, true), // Kritik cihaz: her zaman ON, kapatilamaz
      sensitivity_(sensitivity > 0.0 ? sensitivity : 0.80),
      gasDetected_(false) {
}

GasDetector::GasDetector(const GasDetector& other)
    : Device(other),
      sensitivity_(other.sensitivity_),
      gasDetected_(other.gasDetected_) {
}

GasDetector& GasDetector::operator=(const GasDetector& other) {
    if (this != &other) {
        Device::operator=(other);
        sensitivity_ = other.sensitivity_;
        gasDetected_ = other.gasDetected_;
    }
    return *this;
}

GasDetector::~GasDetector() {
}

double GasDetector::getSensitivity() const {
    return sensitivity_;
}

void GasDetector::setSensitivity(double sensitivity) {
    if (sensitivity > 0.0) {
        sensitivity_ = sensitivity;
    }
}

bool GasDetector::isGasDetected() const {
    return gasDetected_;
}

void GasDetector::setGasDetected(bool detected) {
    gasDetected_ = detected;
}

std::string GasDetector::getStatusString() const {
    std::ostringstream oss;
    oss << Device::getStatusString()
        << " | Sensitivity: " << sensitivity_
        << ", Gas: " << (gasDetected_ ? "DETECTED" : "CLEAR");
    return oss.str();
}

IDevice* GasDetector::clone() const {
    return new GasDetector(*this);
}
