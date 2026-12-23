#include "SecurityManager.h"
#include <iostream>

namespace dev4 {

SecurityManager::SecurityManager(ILogger* logger)
    : logger_(logger),
      securitySystemActive_(true),
      failureMonitor_(),
      userObserver_(NOTIFY_SMS, true, logger),
      securityAlarmHandler_(5),
      securityLightHandler_(5),
      callPoliceHandler_(),
      detectionAlarmHandler_(10),
      blinkingLightHandler_(5, 1),
      callFireStationHandler_() {
    // Wire Observer
    failureMonitor_.attach(&userObserver_);

    // Wire Security Chain: Alarm (5s) -> Lights ON (5s) -> Call Police
    securityAlarmHandler_.setNext(&securityLightHandler_);
    securityLightHandler_.setNext(&callPoliceHandler_);

    // Wire Detection Chain: Alarm (10s, interruptible) -> Blinking Lights (1s, interruptible) -> Call Fire Station
    detectionAlarmHandler_.setNext(&blinkingLightHandler_);
    blinkingLightHandler_.setNext(&callFireStationHandler_);
}

SecurityManager::~SecurityManager() {
    failureMonitor_.detach(&userObserver_);
}

void SecurityManager::setLogger(ILogger* logger) {
    logger_ = logger;
    userObserver_.setLogger(logger);
}

void SecurityManager::setSecurityActive(bool active) {
    securitySystemActive_ = active;
}

bool SecurityManager::isSecurityActive() const {
    return securitySystemActive_;
}

void SecurityManager::setNotificationType(NotificationType type) {
    userObserver_.setNotificationType(type);
}

NotificationType SecurityManager::getNotificationType() const {
    return userObserver_.getNotificationType();
}

void SecurityManager::setNotificationEnabled(bool enabled) {
    userObserver_.setEnabled(enabled);
}

bool SecurityManager::isNotificationEnabled() const {
    return userObserver_.isEnabled();
}

void SecurityManager::attachFailureObserver(IFailureObserver* observer) {
    failureMonitor_.attach(observer);
}

void SecurityManager::detachFailureObserver(IFailureObserver* observer) {
    failureMonitor_.detach(observer);
}

bool SecurityManager::triggerMotionDetected(const std::vector<IDevice*>& devices) {
    lastExecutedSteps_.clear();

    if (!securitySystemActive_) {
        std::cout << "[SECURITY] Motion detected, but Security System is INACTIVE." << std::endl;
        return false;
    }

    EmergencyContext context(&devices, logger_, "Camera");
    securityAlarmHandler_.handle(context);
    lastExecutedSteps_ = context.executedSteps;
    return true;
}

bool SecurityManager::triggerSmokeOrGasDetected(const std::vector<IDevice*>& devices,
                                                const std::string& detectorName) {
    lastExecutedSteps_.clear();

    EmergencyContext context(&devices, logger_, detectorName);
    detectionAlarmHandler_.handle(context);
    lastExecutedSteps_ = context.executedSteps;
    return context.interrupted;
}

void SecurityManager::triggerDeviceFailure(IDevice* device,
                                           NotificationType type,
                                           const std::string& reason) {
    userObserver_.setNotificationType(type);
    failureMonitor_.reportDeviceFailure(device, reason);
}

void SecurityManager::triggerDeviceFailure(IDevice* device,
                                           const std::string& reason) {
    failureMonitor_.reportDeviceFailure(device, reason);
}

Alarm* SecurityManager::getAlarm() const {
    return Alarm::getInstance();
}

const std::vector<std::string>& SecurityManager::getLastExecutedSteps() const {
    return lastExecutedSteps_;
}

} // namespace dev4
