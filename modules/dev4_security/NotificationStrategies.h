#ifndef MSH_DEV4_NOTIFICATION_STRATEGIES_H
#define MSH_DEV4_NOTIFICATION_STRATEGIES_H

#include <string>
#include "INotificationStrategy.h"
#include "common/ILogger.h"

namespace dev4 {

/**
 * Sends a failure notification as a log message (and writes to ILogger if provided).
 */
class LogNotificationStrategy : public INotificationStrategy {
public:
    explicit LogNotificationStrategy(ILogger* logger = NULL);
    virtual ~LogNotificationStrategy();

    virtual void notify(const std::string& deviceLabel, const std::string& reason);
    virtual NotificationType getType() const;

private:
    ILogger* logger_; // Non-owning pointer
};

/**
 * Sends a failure notification by activating the integrated Singleton Alarm.
 */
class AlarmNotificationStrategy : public INotificationStrategy {
public:
    AlarmNotificationStrategy();
    virtual ~AlarmNotificationStrategy();

    virtual void notify(const std::string& deviceLabel, const std::string& reason);
    virtual NotificationType getType() const;
};

/**
 * Sends a failure notification as a simulated SMS message on screen (Scenario Step 27).
 */
class SMSNotificationStrategy : public INotificationStrategy {
public:
    SMSNotificationStrategy();
    virtual ~SMSNotificationStrategy();

    virtual void notify(const std::string& deviceLabel, const std::string& reason);
    virtual NotificationType getType() const;
};

} // namespace dev4

#endif // MSH_DEV4_NOTIFICATION_STRATEGIES_H
