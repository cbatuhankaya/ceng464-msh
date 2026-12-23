#ifndef MSH_DEV4_DETECTION_HANDLERS_H
#define MSH_DEV4_DETECTION_HANDLERS_H

#include "EmergencyHandler.h"

namespace dev4 {

/**
 * Detection Chain Step 1 (REQ14 / Scenario 25):
 * Activates the integrated Alarm for a configured duration (default 10 seconds).
 * Can be interrupted by user key press, cutting the chain immediately.
 */
class DetectionAlarmHandler : public EmergencyHandler {
public:
    explicit DetectionAlarmHandler(int durationSeconds = 10);
    virtual ~DetectionAlarmHandler();

protected:
    virtual bool executeStep(EmergencyContext& context);

private:
    int durationSeconds_;
};

/**
 * Detection Chain Step 2 (REQ15):
 * If user did not close the alarm, blinks active lights ON/OFF with 1-second intervals.
 * Can be interrupted/acknowledged by user key press at any interval.
 */
class BlinkingLightHandler : public EmergencyHandler {
public:
    explicit BlinkingLightHandler(int blinkCycles = 5, int intervalSeconds = 1);
    virtual ~BlinkingLightHandler();

protected:
    virtual bool executeStep(EmergencyContext& context);

private:
    int blinkCycles_;
    int intervalSeconds_;
};

/**
 * Detection Chain Step 3 (REQ16):
 * If user did not acknowledge the blinking lights, calls the Fire Station.
 */
class CallFireStationHandler : public EmergencyHandler {
public:
    CallFireStationHandler();
    virtual ~CallFireStationHandler();

protected:
    virtual bool executeStep(EmergencyContext& context);
};

} // namespace dev4

#endif // MSH_DEV4_DETECTION_HANDLERS_H
