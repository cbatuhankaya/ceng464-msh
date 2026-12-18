#include "LGTV.h"
#include <sstream>

LGTV::LGTV(const std::string& name,
           int volume,
           int channel,
           const std::string& webOsVersion)
    : TV(name, "LG", volume, channel),
      webOsVersion_(webOsVersion) {
}

LGTV::LGTV(const LGTV& other)
    : TV(other),
      webOsVersion_(other.webOsVersion_) {
}

LGTV& LGTV::operator=(const LGTV& other) {
    if (this != &other) {
        TV::operator=(other);
        webOsVersion_ = other.webOsVersion_;
    }
    return *this;
}

LGTV::~LGTV() {
}

std::string LGTV::getWebOsVersion() const {
    return webOsVersion_;
}

void LGTV::setWebOsVersion(const std::string& version) {
    webOsVersion_ = version;
}

std::string LGTV::getStatusString() const {
    std::ostringstream oss;
    oss << TV::getStatusString()
        << ", OS: " << webOsVersion_;
    return oss.str();
}

IDevice* LGTV::clone() const {
    return new LGTV(*this);
}
