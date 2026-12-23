#ifndef MSH_DEV2_DEVICE_H
#define MSH_DEV2_DEVICE_H

#include <string>
#include "common/IDevice.h"
#include "common/Types.h"

class Device : public IDevice {
protected:
    int id_;
    std::string name_;
    DeviceType type_;
    bool poweredOn_;
    bool active_;
    bool critical_;

    static std::string intToString(int value);
    static std::string doubleToString(double value);

public:
    Device(const std::string& name,
           DeviceType type,
           bool defaultPoweredOn,
           bool critical);
    Device(const Device& other);
    Device& operator=(const Device& other);
    virtual ~Device();

    virtual int getId() const;
    virtual void setId(int id);
    virtual std::string getName() const;
    void setName(const std::string& name);
    virtual DeviceType getType() const;

    virtual void powerOn();
    virtual void powerOff();
    virtual bool isPoweredOn() const;

    virtual bool isActive() const;
    virtual void setActive(bool active);
    virtual bool isCritical() const;

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const = 0;

    static std::string typeToString(DeviceType type);
};

#endif // MSH_DEV2_DEVICE_H
