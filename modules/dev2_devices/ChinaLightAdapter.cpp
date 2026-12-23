#include "ChinaLightAdapter.h"
#include <sstream>

ChinaLightAdapter::ChinaLightAdapter(ChinaLight* chinaLight)
    : Light(chinaLight != NULL ? chinaLight->getModelLabel() : "ChinaLight",
            chinaLight != NULL ? chinaLight->getTintCode() : "White",
            chinaLight != NULL ? (chinaLight->getLumens() / 10) : 0),
      adaptee_(chinaLight != NULL ? chinaLight : new ChinaLight()) {
    poweredOn_ = (adaptee_->getVoltageLevel() > 0);
    active_ = adaptee_->checkHardwareOk();
}

ChinaLightAdapter::ChinaLightAdapter(const std::string& name,
                                     const std::string& color,
                                     int illumination)
    : Light(name, color, illumination),
      adaptee_(new ChinaLight(name, color, illumination_ * 10)) {
    poweredOn_ = (adaptee_->getVoltageLevel() > 0);
    active_ = adaptee_->checkHardwareOk();
}

ChinaLightAdapter::ChinaLightAdapter(const ChinaLightAdapter& other)
    : Light(other),
      adaptee_(new ChinaLight(*other.adaptee_)) {
}

ChinaLightAdapter& ChinaLightAdapter::operator=(const ChinaLightAdapter& other) {
    if (this != &other) {
        Light::operator=(other);
        ChinaLight* newCopy = new ChinaLight(*other.adaptee_);
        delete adaptee_;
        adaptee_ = newCopy;
    }
    return *this;
}

ChinaLightAdapter::~ChinaLightAdapter() {
    delete adaptee_;
    adaptee_ = NULL;
}

void ChinaLightAdapter::powerOn() {
    adaptee_->supplyVoltage(220);
    poweredOn_ = true;
}

void ChinaLightAdapter::powerOff() {
    adaptee_->supplyVoltage(0);
    poweredOn_ = false;
}

bool ChinaLightAdapter::isPoweredOn() const {
    return adaptee_->getVoltageLevel() > 0;
}

bool ChinaLightAdapter::isActive() const {
    return adaptee_->checkHardwareOk();
}

void ChinaLightAdapter::setActive(bool active) {
    adaptee_->setHardwareFlag(active);
    active_ = active;
}

std::string ChinaLightAdapter::getColor() const {
    return adaptee_->getTintCode();
}

void ChinaLightAdapter::setColor(const std::string& color) {
    color_ = color;
    adaptee_->setTintCode(color);
}

int ChinaLightAdapter::getIllumination() const {
    return adaptee_->getLumens() / 10;
}

void ChinaLightAdapter::setIllumination(int illumination) {
    Light::setIllumination(illumination);
    adaptee_->setLumens(illumination_ * 10);
}

std::string ChinaLightAdapter::getStatusString() const {
    std::ostringstream oss;
    oss << Device::typeToString(type_) << " " << id_
        << " (" << name_ << ") [Adapter] - "
        << (isPoweredOn() ? "ON" : "OFF")
        << ", " << (isActive() ? "ACTIVE" : "INACTIVE")
        << " | Color: " << getColor()
        << ", Illumination: " << getIllumination() << "% "
        << adaptee_->queryChinaStatus();
    return oss.str();
}

IDevice* ChinaLightAdapter::clone() const {
    return new ChinaLightAdapter(*this);
}

const ChinaLight* ChinaLightAdapter::getAdaptee() const {
    return adaptee_;
}
