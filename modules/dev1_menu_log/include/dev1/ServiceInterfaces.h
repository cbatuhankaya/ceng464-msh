#ifndef DEV1_SERVICE_INTERFACES_H
#define DEV1_SERVICE_INTERFACES_H

#include <iosfwd>

/*
 * Narrow interfaces used by Dev1's MSHFacade.
 * The Integrator implements adapters around Dev2 (DeviceManager),
 * Dev3 (ModeManager / StateManager), and Dev4 (SecurityManager / Alarm).
 * All pointers stored by MSHFacade are non-owning.
 *
 * INPUT RULE: read every answer as a whole line with std::getline, never with
 * "in >> x", and always consume all answers that belong to your operation.
 * LOGGING: pass &FileLogger::getInstance() as ILogger* to modules that support
 * logger injection (e.g., Dev3 StateManager::setLogger, Dev4 SecurityManager).
 */
class IHomeStatusService {
public:
    virtual ~IHomeStatusService() {}
    virtual void showHomeStatus(std::ostream& out) = 0;
};

class IDeviceService {
public:
    virtual ~IDeviceService() {}
    virtual void addDevice(std::istream& in, std::ostream& out) = 0;
    virtual void removeDevice(std::istream& in, std::ostream& out) = 0;
    virtual void powerOnDevice(std::istream& in, std::ostream& out) = 0;
    virtual void powerOffDevice(std::istream& in, std::ostream& out) = 0;
};

class IModeService {
public:
    virtual ~IModeService() {}
    virtual void changeMode(std::istream& in, std::ostream& out) = 0;
};

class IStateService {
public:
    virtual ~IStateService() {}
    virtual void changeState(std::istream& in, std::ostream& out) = 0;
};

class IShutdownService {
public:
    virtual ~IShutdownService() {}
    virtual void shutdown() = 0;
};

#endif // DEV1_SERVICE_INTERFACES_H
