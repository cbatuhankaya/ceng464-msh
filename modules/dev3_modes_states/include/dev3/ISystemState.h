/**
 * @file ISystemState.h
 * @brief State pattern: system operating states (REQ11, REQ12).
 *
 * States do NOT touch devices (so they never conflict with modes, e.g.
 * Scenario 24: Evening mode + Sleep state). Each state carries its
 * name and an operating profile.
 */
#ifndef DEV3_ISYSTEMSTATE_H
#define DEV3_ISYSTEMSTATE_H

#include <string>
#include "common/Types.h"

class ISystemState {
public:
    virtual ~ISystemState() {}

    virtual StateType getType() const = 0;
    /** "Normal", "High Performance", "Low Power", "Sleep" */
    virtual std::string getName() const = 0;
    /** Human readable operating profile. */
    virtual std::string getDescription() const = 0;
    /** Relative performance level of the panel, 0..100 (%). */
    virtual int getPerformanceLevel() const = 0;
    /** Background polling interval of the panel in milliseconds. */
    virtual int getPollingIntervalMs() const = 0;
};

#endif // DEV3_ISYSTEMSTATE_H
