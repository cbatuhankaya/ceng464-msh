#include "SoundSystem.h"
#include <sstream>

static int clampSoundVolume(int volume) {
    if (volume < 0) {
        return 0;
    }
    if (volume > 100) {
        return 100;
    }
    return volume;
}

SoundSystem::SoundSystem(const std::string& name,
                         int volume,
                         const std::string& source)
    : Device(name, DEV_SOUND, false, false), // Senaryo 4 & 12: Music System varsayilan OFF
      volume_(clampSoundVolume(volume)),
      source_(source) {
}

SoundSystem::SoundSystem(const SoundSystem& other)
    : Device(other),
      volume_(other.volume_),
      source_(other.source_) {
}

SoundSystem& SoundSystem::operator=(const SoundSystem& other) {
    if (this != &other) {
        Device::operator=(other);
        volume_ = other.volume_;
        source_ = other.source_;
    }
    return *this;
}

SoundSystem::~SoundSystem() {
}

int SoundSystem::getVolume() const {
    return volume_;
}

void SoundSystem::setVolume(int volume) {
    volume_ = clampSoundVolume(volume);
}

std::string SoundSystem::getSource() const {
    return source_;
}

void SoundSystem::setSource(const std::string& source) {
    source_ = source;
}

std::string SoundSystem::getStatusString() const {
    std::ostringstream oss;
    oss << Device::getStatusString()
        << " | Vol: " << volume_
        << ", Source: " << source_;
    return oss.str();
}

IDevice* SoundSystem::clone() const {
    return new SoundSystem(*this);
}
