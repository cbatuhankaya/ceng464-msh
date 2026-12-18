#include "TV.h"
#include <sstream>

static int clampVolume(int volume) {
    if (volume < 0) {
        return 0;
    }
    if (volume > 100) {
        return 100;
    }
    return volume;
}

TV::TV(const std::string& name,
       const std::string& brand,
       int volume,
       int channel)
    : Device(name, DEV_TV, false, false), // Senaryo 12: TV varsayilan OFF
      brand_(brand),
      volume_(clampVolume(volume)),
      channel_(channel > 0 ? channel : 1) {
}

TV::TV(const TV& other)
    : Device(other),
      brand_(other.brand_),
      volume_(other.volume_),
      channel_(other.channel_) {
}

TV& TV::operator=(const TV& other) {
    if (this != &other) {
        Device::operator=(other);
        brand_ = other.brand_;
        volume_ = other.volume_;
        channel_ = other.channel_;
    }
    return *this;
}

TV::~TV() {
}

std::string TV::getBrand() const {
    return brand_;
}

int TV::getVolume() const {
    return volume_;
}

void TV::setVolume(int volume) {
    volume_ = clampVolume(volume);
}

int TV::getChannel() const {
    return channel_;
}

void TV::setChannel(int channel) {
    if (channel > 0) {
        channel_ = channel;
    }
}

std::string TV::getStatusString() const {
    std::ostringstream oss;
    oss << brand_ << " " << Device::getStatusString()
        << " | Vol: " << volume_
        << ", Ch: " << channel_;
    return oss.str();
}
