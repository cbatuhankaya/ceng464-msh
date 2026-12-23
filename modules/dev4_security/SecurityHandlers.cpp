#include "SecurityHandlers.h"
#include "Alarm.h"
#include "InterruptibleTimer.h"
#include <iostream>
#include <sstream>

namespace dev4 {

// --- SecurityAlarmHandler ---

SecurityAlarmHandler::SecurityAlarmHandler(int durationSeconds)
    : durationSeconds_(durationSeconds) {}

SecurityAlarmHandler::~SecurityAlarmHandler() {}

bool SecurityAlarmHandler::executeStep(EmergencyContext& context) {
    context.executedSteps.push_back("SecurityAlarm");

    std::string reason = "Motion detected by " + context.triggerSource;
    std::cout << "[SECURITY] Step 1: Activating alarm for "
              << durationSeconds_ << " seconds." << std::endl;

    Alarm* alarm = Alarm::getInstance();
    alarm->trigger(reason);

    if (context.logger != NULL) {
        context.logger->log("Security System: Alarm activated (" + reason + ").");
    }

    InterruptibleTimer::waitSeconds(durationSeconds_);
    alarm->silence();

    return true;
}

// --- SecurityLightHandler ---

SecurityLightHandler::SecurityLightHandler(int durationSeconds)
    : durationSeconds_(durationSeconds) {}

SecurityLightHandler::~SecurityLightHandler() {}

bool SecurityLightHandler::executeStep(EmergencyContext& context) {
    context.executedSteps.push_back("SecurityLight");

    std::cout << "[SECURITY] Step 2: Powering ON all active lights for "
              << durationSeconds_ << " seconds." << std::endl;

    std::ostringstream turnedOnIds;
    int lightCount = 0;

    if (context.devices != NULL) {
        for (std::size_t i = 0; i < context.devices->size(); ++i) {
            IDevice* dev = (*context.devices)[i];
            if (dev != NULL && dev->getType() == DEV_LIGHT && dev->isActive()) {
                dev->powerOn();
                if (lightCount > 0) {
                    turnedOnIds << ", ";
                }
                turnedOnIds << dev->getId();
                ++lightCount;
            }
        }
    }

    if (lightCount > 0) {
        std::cout << "[SECURITY] Lights powered ON (IDs: "
                  << turnedOnIds.str() << ")." << std::endl;
    } else {
        std::cout << "[SECURITY] No active lights available to power ON." << std::endl;
    }

    if (context.logger != NULL) {
        context.logger->log("Security System: Active lights powered ON (IDs: " + turnedOnIds.str() + ").");
    }

    InterruptibleTimer::waitSeconds(durationSeconds_);
    return true;
}

// --- CallPoliceHandler ---

CallPoliceHandler::CallPoliceHandler() {}

CallPoliceHandler::~CallPoliceHandler() {}

bool CallPoliceHandler::executeStep(EmergencyContext& context) {
    context.executedSteps.push_back("CallPolice");

    // Exact message expected in Scenario Step 26
    std::cout << "A call is placed to Police." << std::endl;

    if (context.logger != NULL) {
        context.logger->log("Security System: A call is placed to Police.");
    }

    return true;
}

} // namespace dev4
