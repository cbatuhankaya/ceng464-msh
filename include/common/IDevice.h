#ifndef MSH_COMMON_IDEVICE_H
#define MSH_COMMON_IDEVICE_H

#include <string>
#include "Types.h"

class IDevice {
public:
    virtual ~IDevice() {}

    virtual int getId() const = 0;
    virtual void setId(int id) = 0;
    virtual std::string getName() const = 0;
    virtual DeviceType getType() const = 0;

    virtual void powerOn() = 0;
    virtual void powerOff() = 0;
    virtual bool isPoweredOn() const = 0;

    virtual bool isActive() const = 0;
    virtual void setActive(bool active) = 0;

    // Critical devices (Smoke/Gas Detectors & Alarm) cannot be powered off
    virtual bool isCritical() const = 0;

    virtual std::string getStatusString() const = 0;
    virtual IDevice* clone() const = 0;
};

#endif // MSH_COMMON_IDEVICE_H
