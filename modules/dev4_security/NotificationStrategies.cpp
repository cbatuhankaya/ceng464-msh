#include "NotificationStrategies.h"
#include "Alarm.h"
#include <iostream>

namespace dev4 {

// --- LogNotificationStrategy ---

LogNotificationStrategy::LogNotificationStrategy(ILogger* logger)
    : logger_(logger) {}

LogNotificationStrategy::~LogNotificationStrategy() {}

void LogNotificationStrategy::notify(const std::string& deviceLabel, const std::string& reason) {
    std::string message = "A log message is recorded (" + deviceLabel + " failure).";
    std::cout << message << std::endl;
    if (logger_ != NULL) {
        std::string fullLog = message;
        if (!reason.empty()) {
            fullLog += " Reason: " + reason;
        }
        logger_->log(fullLog);
    }
}

NotificationType LogNotificationStrategy::getType() const {
    return NOTIFY_LOG;
}

// --- AlarmNotificationStrategy ---

AlarmNotificationStrategy::AlarmNotificationStrategy() {}

AlarmNotificationStrategy::~AlarmNotificationStrategy() {}

void AlarmNotificationStrategy::notify(const std::string& deviceLabel, const std::string& reason) {
    std::string detail = deviceLabel + " failure";
    if (!reason.empty()) {
        detail += " - " + reason;
    }
    std::cout << "An alarm is triggered (" << deviceLabel << " failure)." << std::endl;
    Alarm::getInstance()->trigger(detail);
}

NotificationType AlarmNotificationStrategy::getType() const {
    return NOTIFY_ALARM;
}

// --- SMSNotificationStrategy ---

SMSNotificationStrategy::SMSNotificationStrategy() {}

SMSNotificationStrategy::~SMSNotificationStrategy() {}

void SMSNotificationStrategy::notify(const std::string& deviceLabel, const std::string& reason) {
    (void)reason; // Scenario Step 27 expects exact output format
    std::cout << "A SMS is sent (" << deviceLabel << " failure)." << std::endl;
}

NotificationType SMSNotificationStrategy::getType() const {
    return NOTIFY_SMS;
}

} // namespace dev4
