#ifndef MSH_DEV4_SECURITY_MANAGER_H
#define MSH_DEV4_SECURITY_MANAGER_H

#include <string>
#include <vector>
#include "Alarm.h"
#include "FailureMonitor.h"
#include "SecurityHandlers.h"
#include "DetectionHandlers.h"
#include "common/IDevice.h"
#include "common/ILogger.h"
#include "common/Types.h"

namespace dev4 {

/**
 * Facade-like coordinator for the entire Developer 4 subsystem:
 * - Singleton Alarm actuator
 * - Device Failure Notification (Observer + Strategy, REQ9)
 * - Security System Chain (Chain of Responsibility, REQ13)
 * - Detection System Chain (Chain of Responsibility, REQ14-REQ16)
 */
class SecurityManager {
public:
    explicit SecurityManager(ILogger* logger = NULL);
    ~SecurityManager();

    // Configuration
    void setLogger(ILogger* logger);

    void setSecurityActive(bool active);
    bool isSecurityActive() const;

    void setNotificationType(NotificationType type);
    NotificationType getNotificationType() const;

    void setNotificationEnabled(bool enabled);
    bool isNotificationEnabled() const;

    void attachFailureObserver(IFailureObserver* observer);
    void detachFailureObserver(IFailureObserver* observer);

    // Core triggers (aligned with shared contract and Scenarios 25-27)
    // Returns true if Security System executed its full sequence, false if inactive.
    bool triggerMotionDetected(const std::vector<IDevice*>& devices);

    // Returns true if user interrupted the sequence before Fire Station was called,
    // false if sequence escalated all the way to Fire Station.
    bool triggerSmokeOrGasDetected(const std::vector<IDevice*>& devices,
                                   const std::string& detectorName = "Smoke Detector");

    // Triggers failure with explicit notification type (updates active preference)
    void triggerDeviceFailure(IDevice* device,
                              NotificationType type,
                              const std::string& reason = "Device broken");

    // Triggers failure using the currently configured notification preference
    void triggerDeviceFailure(IDevice* device,
                              const std::string& reason = "Device broken");

    // Accessors
    Alarm* getAlarm() const;
    const std::vector<std::string>& getLastExecutedSteps() const;

private:
    // Prevent copying (owns chain handlers & internal observer wiring)
    SecurityManager(const SecurityManager&);
    SecurityManager& operator=(const SecurityManager&);

    ILogger* logger_; // Non-owning pointer
    bool securitySystemActive_;

    // Failure notification subsystem (Observer + Strategy)
    DeviceFailureMonitor failureMonitor_;
    UserFailureObserver userObserver_;

    // Security System Chain of Responsibility
    SecurityAlarmHandler securityAlarmHandler_;
    SecurityLightHandler securityLightHandler_;
    CallPoliceHandler callPoliceHandler_;

    // Detection System Chain of Responsibility
    DetectionAlarmHandler detectionAlarmHandler_;
    BlinkingLightHandler blinkingLightHandler_;
    CallFireStationHandler callFireStationHandler_;

    std::vector<std::string> lastExecutedSteps_;
};

} // namespace dev4

#endif // MSH_DEV4_SECURITY_MANAGER_H
