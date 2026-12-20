#ifndef MSH_DEV4_SECURITY_HANDLERS_H
#define MSH_DEV4_SECURITY_HANDLERS_H

#include "EmergencyHandler.h"

namespace dev4 {

/**
 * Security Chain Step 1 (REQ13 / Scenario 26):
 * Activates the integrated Alarm for a configured duration (default 5 seconds).
 */
class SecurityAlarmHandler : public EmergencyHandler {
public:
    explicit SecurityAlarmHandler(int durationSeconds = 5);
    virtual ~SecurityAlarmHandler();

protected:
    virtual bool executeStep(EmergencyContext& context);

private:
    int durationSeconds_;
};

/**
 * Security Chain Step 2 (REQ13 / Scenario 26):
 * Powers ON all active lights in the home for a configured duration (default 5 seconds).
 */
class SecurityLightHandler : public EmergencyHandler {
public:
    explicit SecurityLightHandler(int durationSeconds = 5);
    virtual ~SecurityLightHandler();

protected:
    virtual bool executeStep(EmergencyContext& context);

private:
    int durationSeconds_;
};

/**
 * Security Chain Step 3 (REQ13 / Scenario 26):
 * Places an emergency call to the Police.
 */
class CallPoliceHandler : public EmergencyHandler {
public:
    CallPoliceHandler();
    virtual ~CallPoliceHandler();

protected:
    virtual bool executeStep(EmergencyContext& context);
};

} // namespace dev4

#endif // MSH_DEV4_SECURITY_HANDLERS_H
