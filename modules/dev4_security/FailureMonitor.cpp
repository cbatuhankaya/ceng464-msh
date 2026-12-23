#include "FailureMonitor.h"
#include "NotificationStrategies.h"
#include <algorithm>
#include <iostream>
#include <sstream>

namespace dev4 {

// --- UserFailureObserver ---

UserFailureObserver::UserFailureObserver(NotificationType initialType,
                                         bool enabled,
                                         ILogger* logger)
    : strategy_(NULL),
      currentType_(initialType),
      enabled_(enabled),
      logger_(logger) {
    strategy_ = createStrategy(initialType);
}

UserFailureObserver::~UserFailureObserver() {
    delete strategy_;
    strategy_ = NULL;
}

INotificationStrategy* UserFailureObserver::createStrategy(NotificationType type) const {
    switch (type) {
        case NOTIFY_LOG:
            return new LogNotificationStrategy(logger_);
        case NOTIFY_ALARM:
            return new AlarmNotificationStrategy();
        case NOTIFY_SMS:
        default:
            return new SMSNotificationStrategy();
    }
}

void UserFailureObserver::setNotificationType(NotificationType type) {
    delete strategy_;
    currentType_ = type;
    strategy_ = createStrategy(type);
}

NotificationType UserFailureObserver::getNotificationType() const {
    return currentType_;
}

void UserFailureObserver::setEnabled(bool enabled) {
    enabled_ = enabled;
}

bool UserFailureObserver::isEnabled() const {
    return enabled_;
}

void UserFailureObserver::setLogger(ILogger* logger) {
    logger_ = logger;
    if (currentType_ == NOTIFY_LOG) {
        setNotificationType(NOTIFY_LOG);
    }
}

std::string UserFailureObserver::formatDeviceLabel(const IDevice* device) {
    if (device == NULL) {
        return "Unknown Device";
    }
    std::string typeName;
    switch (device->getType()) {
        case DEV_LIGHT:          typeName = "Light"; break;
        case DEV_CAMERA:         typeName = "Camera"; break;
        case DEV_TV:             typeName = "TV"; break;
        case DEV_SOUND:          typeName = "Sound System"; break;
        case DEV_SMOKE_DETECTOR: typeName = "Smoke Detector"; break;
        case DEV_GAS_DETECTOR:   typeName = "Gas Detector"; break;
        case DEV_ALARM:          typeName = "Alarm"; break;
        default:                 typeName = device->getName(); break;
    }

    std::ostringstream oss;
    oss << typeName << " " << device->getId();
    return oss.str();
}

void UserFailureObserver::onDeviceFailed(IDevice* device, const std::string& reason) {
    if (device == NULL || !enabled_ || strategy_ == NULL) {
        return;
    }
    std::string label = formatDeviceLabel(device);
    strategy_->notify(label, reason);
}

// --- DeviceFailureMonitor (Subject) ---

DeviceFailureMonitor::DeviceFailureMonitor() {}

DeviceFailureMonitor::~DeviceFailureMonitor() {}

void DeviceFailureMonitor::attach(IFailureObserver* observer) {
    if (observer == NULL) {
        return;
    }
    std::vector<IFailureObserver*>::iterator it =
        std::find(observers_.begin(), observers_.end(), observer);
    if (it == observers_.end()) {
        observers_.push_back(observer);
    }
}

void DeviceFailureMonitor::detach(IFailureObserver* observer) {
    std::vector<IFailureObserver*>::iterator it =
        std::find(observers_.begin(), observers_.end(), observer);
    if (it != observers_.end()) {
        observers_.erase(it);
    }
}

void DeviceFailureMonitor::reportDeviceFailure(IDevice* device, const std::string& reason) {
    if (device == NULL) {
        return;
    }

    // Mark the failed device as INACTIVE (Scenario Step 27)
    device->setActive(false);

    for (std::size_t i = 0; i < observers_.size(); ++i) {
        if (observers_[i] != NULL) {
            observers_[i]->onDeviceFailed(device, reason);
        }
    }
}

} // namespace dev4
