#include "DetectionHandlers.h"
#include "Alarm.h"
#include "InterruptibleTimer.h"
#include <iostream>

namespace dev4 {

// --- DetectionAlarmHandler ---

DetectionAlarmHandler::DetectionAlarmHandler(int durationSeconds)
    : durationSeconds_(durationSeconds) {}

DetectionAlarmHandler::~DetectionAlarmHandler() {}

bool DetectionAlarmHandler::executeStep(EmergencyContext& context) {
    context.executedSteps.push_back("DetectionAlarm");

    std::string reason = context.triggerSource + " triggered hazard alert";
    std::cout << "[DETECTION] Step 1: Activating alarm for "
              << durationSeconds_
              << " seconds. Press any key to acknowledge..." << std::endl;

    Alarm* alarm = Alarm::getInstance();
    alarm->trigger(reason);

    if (context.logger != NULL) {
        context.logger->log("Detection System: Alarm activated (" + reason + ").");
    }

    bool acknowledged = InterruptibleTimer::waitInterruptible(durationSeconds_);
    if (acknowledged) {
        alarm->silence();
        context.interrupted = true;
        std::cout << "[DETECTION] Alarm acknowledged by user. Sequence stopped." << std::endl;
        if (context.logger != NULL) {
            context.logger->log("Detection System: Alarm acknowledged by user; sequence cut.");
        }
        return false; // Cut the chain here (REQ14 / Scenario 25)
    }

    std::cout << "[DETECTION] Alarm not closed in time. Escalating to lighting alert..." << std::endl;
    return true;
}

// --- BlinkingLightHandler ---

BlinkingLightHandler::BlinkingLightHandler(int blinkCycles, int intervalSeconds)
    : blinkCycles_(blinkCycles), intervalSeconds_(intervalSeconds) {}

BlinkingLightHandler::~BlinkingLightHandler() {}

bool BlinkingLightHandler::executeStep(EmergencyContext& context) {
    context.executedSteps.push_back("BlinkingLight");

    std::cout << "[DETECTION] Step 2: Performing lighting ON/OFF with "
              << intervalSeconds_
              << " second interval. Press any key to acknowledge..." << std::endl;

    if (context.logger != NULL) {
        context.logger->log("Detection System: Blinking lights ON/OFF (1s interval).");
    }

    // Collect active lights once before toggling
    std::vector<IDevice*> activeLights;
    if (context.devices != NULL) {
        for (std::size_t i = 0; i < context.devices->size(); ++i) {
            IDevice* dev = (*context.devices)[i];
            if (dev != NULL && dev->getType() == DEV_LIGHT && dev->isActive()) {
                activeLights.push_back(dev);
            }
        }
    }

    bool turnOn = true;
    for (int cycle = 0; cycle < blinkCycles_; ++cycle) {
        for (std::size_t i = 0; i < activeLights.size(); ++i) {
            if (turnOn) {
                activeLights[i]->powerOn();
            } else {
                activeLights[i]->powerOff();
            }
        }
        std::cout << "[DETECTION] Lights toggled " << (turnOn ? "ON" : "OFF")
                  << " (cycle " << (cycle + 1) << "/" << blinkCycles_ << ")." << std::endl;

        bool acknowledged = InterruptibleTimer::waitInterruptible(intervalSeconds_);
        if (acknowledged) {
            Alarm::getInstance()->silence();
            context.interrupted = true;
            std::cout << "[DETECTION] Lighting alert acknowledged by user. Sequence stopped." << std::endl;
            if (context.logger != NULL) {
                context.logger->log("Detection System: Lighting alert acknowledged; sequence cut.");
            }
            return false; // Cut the chain here (REQ15)
        }

        turnOn = !turnOn;
    }

    std::cout << "[DETECTION] Lighting alert not acknowledged. Escalating to Fire Station..." << std::endl;
    return true;
}

// --- CallFireStationHandler ---

CallFireStationHandler::CallFireStationHandler() {}

CallFireStationHandler::~CallFireStationHandler() {}

bool CallFireStationHandler::executeStep(EmergencyContext& context) {
    context.executedSteps.push_back("CallFireStation");

    Alarm::getInstance()->silence();

    std::cout << "A call is placed to Fire Station." << std::endl;

    if (context.logger != NULL) {
        context.logger->log("Detection System: A call is placed to Fire Station.");
    }

    return true;
}

} // namespace dev4
