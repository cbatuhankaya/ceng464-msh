#include "Device.h"
#include <sstream>

Device::Device(const std::string& name,
               DeviceType type,
               bool defaultPoweredOn,
               bool critical)
    : id_(0),
      name_(name),
      type_(type),
      poweredOn_(defaultPoweredOn),
      active_(true),
      critical_(critical) {
}

Device::Device(const Device& other)
    : id_(0), // Prototype kopyasina yeni benzersiz ID DeviceManager tarafindan atanir
      name_(other.name_),
      type_(other.type_),
      poweredOn_(other.poweredOn_),
      active_(other.active_),
      critical_(other.critical_) {
}

Device& Device::operator=(const Device& other) {
    if (this != &other) {
        name_ = other.name_;
        type_ = other.type_;
        poweredOn_ = other.poweredOn_;
        active_ = other.active_;
        critical_ = other.critical_;
    }
    return *this;
}

Device::~Device() {
}

std::string Device::intToString(int value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

std::string Device::doubleToString(double value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

int Device::getId() const {
    return id_;
}

void Device::setId(int id) {
    id_ = id;
}

std::string Device::getName() const {
    return name_;
}

void Device::setName(const std::string& name) {
    name_ = name;
}

DeviceType Device::getType() const {
    return type_;
}

void Device::powerOn() {
    poweredOn_ = true;
}

void Device::powerOff() {
    if (critical_) {
        // Kritik cihazlar (Detector ve Alarm) kapatilamaz.
        poweredOn_ = true;
        return;
    }
    poweredOn_ = false;
}

bool Device::isPoweredOn() const {
    return poweredOn_;
}

bool Device::isActive() const {
    return active_;
}

void Device::setActive(bool active) {
    active_ = active;
}

bool Device::isCritical() const {
    return critical_;
}

std::string Device::getStatusString() const {
    std::ostringstream oss;
    oss << typeToString(type_) << " " << id_
        << " (" << name_ << ") - "
        << (poweredOn_ ? "ON" : "OFF")
        << ", " << (active_ ? "ACTIVE" : "INACTIVE");
    if (critical_) {
        oss << " [CRITICAL]";
    }
    return oss.str();
}

std::string Device::typeToString(DeviceType type) {
    switch (type) {
        case DEV_LIGHT:          return "Light";
        case DEV_CAMERA:         return "Camera";
        case DEV_TV:             return "TV";
        case DEV_SOUND:          return "Sound System";
        case DEV_SMOKE_DETECTOR: return "Smoke Detector";
        case DEV_GAS_DETECTOR:   return "Gas Detector";
        case DEV_ALARM:          return "Alarm";
        default:                 return "Unknown";
    }
}
