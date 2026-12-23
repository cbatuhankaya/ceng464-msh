#include "SamsungTV.h"
#include <sstream>

SamsungTV::SamsungTV(const std::string& name,
                     int volume,
                     int channel,
                     bool smartHubEnabled)
    : TV(name, "Samsung", volume, channel),
      smartHubEnabled_(smartHubEnabled) {
}

SamsungTV::SamsungTV(const SamsungTV& other)
    : TV(other),
      smartHubEnabled_(other.smartHubEnabled_) {
}

SamsungTV& SamsungTV::operator=(const SamsungTV& other) {
    if (this != &other) {
        TV::operator=(other);
        smartHubEnabled_ = other.smartHubEnabled_;
    }
    return *this;
}

SamsungTV::~SamsungTV() {
}

bool SamsungTV::isSmartHubEnabled() const {
    return smartHubEnabled_;
}

void SamsungTV::setSmartHubEnabled(bool enabled) {
    smartHubEnabled_ = enabled;
}

std::string SamsungTV::getStatusString() const {
    std::ostringstream oss;
    oss << TV::getStatusString()
        << ", SmartHub: " << (smartHubEnabled_ ? "ON" : "OFF");
    return oss.str();
}

IDevice* SamsungTV::clone() const {
    return new SamsungTV(*this);
}
