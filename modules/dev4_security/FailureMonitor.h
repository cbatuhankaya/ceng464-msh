#ifndef MSH_DEV4_FAILURE_MONITOR_H
#define MSH_DEV4_FAILURE_MONITOR_H

#include <string>
#include <vector>
#include "IFailureObserver.h"
#include "INotificationStrategy.h"
#include "common/IDevice.h"
#include "common/ILogger.h"
#include "common/Types.h"

namespace dev4 {

/**
 * Concrete Observer (and Strategy Context) that notifies the user about
 * device failures using the user-selected NotificationType (Log / Alarm / SMS).
 * Notification is optional and can be enabled or disabled by the user.
 */
class UserFailureObserver : public IFailureObserver {
public:
    UserFailureObserver(NotificationType initialType = NOTIFY_SMS,
                        bool enabled = true,
                        ILogger* logger = NULL);
    virtual ~UserFailureObserver();

    // IFailureObserver implementation
    virtual void onDeviceFailed(IDevice* device, const std::string& reason);

    // Strategy selection & optional toggle
    void setNotificationType(NotificationType type);
    NotificationType getNotificationType() const;

    void setEnabled(bool enabled);
    bool isEnabled() const;

    void setLogger(ILogger* logger);

    // Formats a device label such as "Light 2" or "Camera 1"
    static std::string formatDeviceLabel(const IDevice* device);

private:
    // Prevent accidental shallow copying of owned strategy pointer (C++98)
    UserFailureObserver(const UserFailureObserver&);
    UserFailureObserver& operator=(const UserFailureObserver&);

    INotificationStrategy* createStrategy(NotificationType type) const;

    INotificationStrategy* strategy_;
    NotificationType currentType_;
    bool enabled_;
    ILogger* logger_; // Non-owning pointer
};

/**
 * Observer Subject that monitors device failures.
 * When a device fails, marks the device INACTIVE and notifies all attached observers.
 */
class DeviceFailureMonitor {
public:
    DeviceFailureMonitor();
    ~DeviceFailureMonitor();

    void attach(IFailureObserver* observer);
    void detach(IFailureObserver* observer);

    void reportDeviceFailure(IDevice* device, const std::string& reason = "Device broken");

private:
    std::vector<IFailureObserver*> observers_; // Non-owning pointers
};

} // namespace dev4

#endif // MSH_DEV4_FAILURE_MONITOR_H
