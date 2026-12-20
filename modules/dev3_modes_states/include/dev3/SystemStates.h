/**
 * @file SystemStates.h
 * @brief Concrete system states: Normal, High Performance, Low Power, Sleep.
 */
#ifndef DEV3_SYSTEMSTATES_H
#define DEV3_SYSTEMSTATES_H

#include "dev3/ISystemState.h"

class NormalState : public ISystemState {
public:
    virtual StateType getType() const { return STATE_NORMAL; }
    virtual std::string getName() const { return "Normal"; }
    virtual std::string getDescription() const { return "Balanced performance and power consumption"; }
    virtual int getPerformanceLevel() const { return 70; }
    virtual int getPollingIntervalMs() const { return 500; }
};

class HighPerformanceState : public ISystemState {
public:
    virtual StateType getType() const { return STATE_HIGH_PERF; }
    virtual std::string getName() const { return "High Performance"; }
    virtual std::string getDescription() const { return "Maximum responsiveness, highest power consumption"; }
    virtual int getPerformanceLevel() const { return 100; }
    virtual int getPollingIntervalMs() const { return 100; }
};

class LowPowerState : public ISystemState {
public:
    virtual StateType getType() const { return STATE_LOW_POWER; }
    virtual std::string getName() const { return "Low Power"; }
    virtual std::string getDescription() const { return "Reduced performance to save energy"; }
    virtual int getPerformanceLevel() const { return 40; }
    virtual int getPollingIntervalMs() const { return 1000; }
};

class SleepState : public ISystemState {
public:
    virtual StateType getType() const { return STATE_SLEEP; }
    virtual std::string getName() const { return "Sleep"; }
    virtual std::string getDescription() const { return "Minimal activity, only critical monitoring"; }
    virtual int getPerformanceLevel() const { return 10; }
    virtual int getPollingIntervalMs() const { return 2000; }
};

#endif // DEV3_SYSTEMSTATES_H
