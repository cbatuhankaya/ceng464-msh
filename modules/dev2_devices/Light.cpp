#include "Light.h"
#include <sstream>

static int clampIllumination(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}

Light::Light(const std::string& name,
             const std::string& color,
             int illumination)
    : Device(name, DEV_LIGHT, true, false), // Senaryo 12: Light varsayilan ON
      color_(color),
      illumination_(clampIllumination(illumination)) {
}

Light::Light(const Light& other)
    : Device(other),
      color_(other.color_),
      illumination_(other.illumination_) {
}

Light& Light::operator=(const Light& other) {
    if (this != &other) {
        Device::operator=(other);
        color_ = other.color_;
        illumination_ = other.illumination_;
    }
    return *this;
}

Light::~Light() {
}

std::string Light::getColor() const {
    return color_;
}

void Light::setColor(const std::string& color) {
    color_ = color;
}

int Light::getIllumination() const {
    return illumination_;
}

void Light::setIllumination(int illumination) {
    illumination_ = clampIllumination(illumination);
}

std::string Light::getStatusString() const {
    std::ostringstream oss;
    oss << Device::getStatusString()
        << " | Color: " << color_
        << ", Illumination: " << illumination_ << "%";
    return oss.str();
}

IDevice* Light::clone() const {
    return new Light(*this);
}
