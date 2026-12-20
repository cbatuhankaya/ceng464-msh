/**
 * @file IModeStrategy.h
 * @brief Strategy interface for MSH operating modes (REQ7).
 *
 * Developer 3 - modules/dev3_modes_states
 * Pattern: Strategy (+ Template Method inside BaseModeStrategy)
 * Standard: C++98
 */
#ifndef DEV3_IMODESTRATEGY_H
#define DEV3_IMODESTRATEGY_H

#include <string>
#include <vector>
#include "common/Types.h"
#include "common/IDevice.h"

/**
 * Strategy interface: every concrete mode knows how to configure
 * the given device list.
 */
class IModeStrategy {
public:
    virtual ~IModeStrategy() {}

    /** Applies the mode to the devices. Returns how many devices changed power state. */
    virtual int apply(const std::vector<IDevice*>& devices) const = 0;

    virtual ModeType getType() const = 0;
    virtual std::string getName() const = 0;

    /** Desired power of the mode-controlled device groups. */
    virtual bool isLightOn() const = 0;
    virtual bool isTvOn() const = 0;
    virtual bool isMusicOn() const = 0;
};

/**
 * Common skeleton for all modes (Template Method).
 * apply() is implemented once here; subclasses only answer
 * isLightOn() / isTvOn() / isMusicOn() / getName() / getType().
 *
 * Fixed rules (identical for every mode):
 *  - Camera, Smoke and Gas detectors are always ON.
 *  - Critical devices (isCritical()==true) are never powered off.
 *  - Inactive (broken) devices are skipped.
 *  - NULL entries and device types not controlled by modes (e.g. Alarm) are ignored.
 */
class BaseModeStrategy : public IModeStrategy {
public:
    virtual ~BaseModeStrategy() {}
    virtual int apply(const std::vector<IDevice*>& devices) const;

protected:
    BaseModeStrategy() {}

    /** Returns true if the device power state was changed. */
    static bool setDevicePower(IDevice* device, bool on);

private:
    BaseModeStrategy(const BaseModeStrategy&);
    BaseModeStrategy& operator=(const BaseModeStrategy&);
};

#endif // DEV3_IMODESTRATEGY_H
