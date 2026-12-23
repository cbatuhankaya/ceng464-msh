#ifndef MSH_DEV4_ALARM_H
#define MSH_DEV4_ALARM_H

#include <string>
#include "common/IDevice.h"

namespace dev4 {

/**
 * Alarm is an integrated single actuator in MSH that cannot be duplicated,
 * updated, or powered off by the user.
 * Design Pattern: Singleton (C++98 Meyer's Singleton)
 */
class Alarm : public IDevice {
public:
    static Alarm* getInstance();

    // IDevice interface implementation
    virtual int getId() const;
    virtual void setId(int id);
    virtual std::string getName() const;
    virtual DeviceType getType() const;

    virtual void powerOn();
    virtual void powerOff();
    virtual bool isPoweredOn() const;

    virtual bool isActive() const;
    virtual void setActive(bool active);

    virtual bool isCritical() const;

    virtual std::string getStatusString() const;
    virtual IDevice* clone() const;

    // Alarm-specific actuator operations
    void trigger(const std::string& reason);
    void silence();
    bool isTriggered() const;
    std::string getLastReason() const;

private:
    Alarm();
    ~Alarm();

    // C++98 style: prevent copying and assignment
    Alarm(const Alarm&);
    Alarm& operator=(const Alarm&);

    int id_;
    std::string name_;
    bool poweredOn_;
    bool active_;
    bool triggered_;
    std::string lastReason_;
};

} // namespace dev4

#endif // MSH_DEV4_ALARM_H
