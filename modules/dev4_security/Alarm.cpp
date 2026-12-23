#include "Alarm.h"
#include <iostream>
#include <sstream>

namespace dev4 {

Alarm::Alarm()
    : id_(0),
      name_("MSH-Integrated-Alarm"),
      poweredOn_(true),
      active_(true),
      triggered_(false),
      lastReason_("") {}

Alarm::~Alarm() {}

Alarm* Alarm::getInstance() {
    static Alarm instance;
    return &instance;
}

int Alarm::getId() const {
    return id_;
}

void Alarm::setId(int id) {
    id_ = id;
}

std::string Alarm::getName() const {
    return name_;
}

DeviceType Alarm::getType() const {
    return DEV_ALARM;
}

void Alarm::powerOn() {
    poweredOn_ = true;
}

void Alarm::powerOff() {
    // Critical device: cannot be powered off (MSH spec 2.4)
    std::cout << "[ALARM] Critical device: Alarm cannot be powered off." << std::endl;
    poweredOn_ = true;
}

bool Alarm::isPoweredOn() const {
    return poweredOn_;
}

bool Alarm::isActive() const {
    return active_;
}

void Alarm::setActive(bool active) {
    active_ = active;
}

bool Alarm::isCritical() const {
    return true;
}

std::string Alarm::getStatusString() const {
    std::ostringstream oss;
    oss << "Alarm [ID: " << id_
        << ", Name: " << name_
        << ", Power: " << (poweredOn_ ? "ON" : "OFF")
        << ", Status: " << (active_ ? "ACTIVE" : "INACTIVE")
        << ", State: " << (triggered_ ? "RINGING" : "STANDBY") << "]";
    return oss.str();
}

IDevice* Alarm::clone() const {
    // Singleton cannot be duplicated; return the single existing instance
    return Alarm::getInstance();
}

void Alarm::trigger(const std::string& reason) {
    if (!active_) {
        std::cout << "[ALARM] Alarm is INACTIVE and cannot be triggered." << std::endl;
        return;
    }
    triggered_ = true;
    lastReason_ = reason;
    std::cout << "[ALARM] ACTIVATED! Reason: " << reason << std::endl;
}

void Alarm::silence() {
    if (triggered_) {
        triggered_ = false;
        std::cout << "[ALARM] Silenced." << std::endl;
    }
}

bool Alarm::isTriggered() const {
    return triggered_;
}

std::string Alarm::getLastReason() const {
    return lastReason_;
}

} // namespace dev4
