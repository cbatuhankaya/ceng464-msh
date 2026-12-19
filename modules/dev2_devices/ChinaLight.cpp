#include "ChinaLight.h"
#include <sstream>

static int clampLumens(int lumens) {
    if (lumens < 0) {
        return 0;
    }
    if (lumens > 1000) {
        return 1000;
    }
    return lumens;
}

ChinaLight::ChinaLight(const std::string& modelLabel,
                       const std::string& tintCode,
                       int lumens)
    : modelLabel_(modelLabel),
      tintCode_(tintCode),
      voltageLevel_(0), // Varsayilan 0V (Senaryo 30-31: once eklenir, sonra acilir)
      lumens_(clampLumens(lumens)),
      hardwareOk_(true) {
}

ChinaLight::ChinaLight(const ChinaLight& other)
    : modelLabel_(other.modelLabel_),
      tintCode_(other.tintCode_),
      voltageLevel_(other.voltageLevel_),
      lumens_(other.lumens_),
      hardwareOk_(other.hardwareOk_) {
}

ChinaLight& ChinaLight::operator=(const ChinaLight& other) {
    if (this != &other) {
        modelLabel_ = other.modelLabel_;
        tintCode_ = other.tintCode_;
        voltageLevel_ = other.voltageLevel_;
        lumens_ = other.lumens_;
        hardwareOk_ = other.hardwareOk_;
    }
    return *this;
}

ChinaLight::~ChinaLight() {
}

std::string ChinaLight::getModelLabel() const {
    return modelLabel_;
}

void ChinaLight::setModelLabel(const std::string& label) {
    modelLabel_ = label;
}

std::string ChinaLight::getTintCode() const {
    return tintCode_;
}

void ChinaLight::setTintCode(const std::string& code) {
    tintCode_ = code;
}

void ChinaLight::supplyVoltage(int volts) {
    voltageLevel_ = (volts > 0) ? volts : 0;
}

int ChinaLight::getVoltageLevel() const {
    return voltageLevel_;
}

void ChinaLight::setLumens(int lumens) {
    lumens_ = clampLumens(lumens);
}

int ChinaLight::getLumens() const {
    return lumens_;
}

void ChinaLight::setHardwareFlag(bool ok) {
    hardwareOk_ = ok;
}

bool ChinaLight::checkHardwareOk() const {
    return hardwareOk_;
}

std::string ChinaLight::queryChinaStatus() const {
    std::ostringstream oss;
    oss << "[CN-HW " << modelLabel_
        << " | " << voltageLevel_ << "V"
        << " | Tint: " << tintCode_
        << " | " << lumens_ << " lm"
        << " | HW: " << (hardwareOk_ ? "OK" : "FAIL") << "]";
    return oss.str();
}
