/**
 * @file ModeStrategies.cpp
 * @brief Shared apply() algorithm of all mode strategies (REQ7).
 */
#include "dev3/ModeStrategies.h"

bool BaseModeStrategy::setDevicePower(IDevice* device, bool on)
{
    if (device == NULL) {
        return false;
    }
    if (on) {
        if (!device->isPoweredOn()) {
            device->powerOn();
            return true;
        }
        return false;
    }
    // Critical devices (detectors, alarm) can never be powered off.
    if (device->isCritical()) {
        return false;
    }
    if (device->isPoweredOn()) {
        device->powerOff();
        return true;
    }
    return false;
}

int BaseModeStrategy::apply(const std::vector<IDevice*>& devices) const
{
    int changed = 0;
    for (std::vector<IDevice*>::size_type i = 0; i < devices.size(); ++i) {
        IDevice* device = devices[i];
        if (device == NULL) {
            continue;
        }
        // Broken devices are not touched (Dev 4 marks them with setActive(false)).
        if (!device->isActive()) {
            continue;
        }

        bool handled = true;
        bool wantOn = false;
        switch (device->getType()) {
        case DEV_LIGHT:
            wantOn = isLightOn();
            break;
        case DEV_TV:
            wantOn = isTvOn();
            break;
        case DEV_SOUND:
            wantOn = isMusicOn();
            break;
        case DEV_CAMERA:
        case DEV_SMOKE_DETECTOR:
        case DEV_GAS_DETECTOR:
            wantOn = true; // always ON in every mode
            break;
        default:
            handled = false; // e.g. DEV_ALARM: not controlled by modes
            break;
        }

        if (handled && setDevicePower(device, wantOn)) {
            ++changed;
        }
    }
    return changed;
}
