#ifndef DEV1_MSH_FACADE_H
#define DEV1_MSH_FACADE_H

#include "dev1/ServiceInterfaces.h"
#include "dev1/FileLogger.h"
#include <iosfwd>
#include <cstddef>
#include <string>

class MSHFacade {
public:
    MSHFacade(IHomeStatusService* statusService = NULL,
              IDeviceService* deviceService = NULL,
              IModeService* modeService = NULL,
              IStateService* stateService = NULL,
              IShutdownService* shutdownService = NULL,
              ILogger* logger = NULL);

    void setHomeStatusService(IHomeStatusService* service);
    void setDeviceService(IDeviceService* service);
    void setModeService(IModeService* service);
    void setStateService(IStateService* service);
    void setShutdownService(IShutdownService* service);
    void setLogger(ILogger* logger);

    void getHomeStatus(std::ostream& out);
    void addDevice(std::istream& in, std::ostream& out);
    void removeDevice(std::istream& in, std::ostream& out);
    void powerOnDevice(std::istream& in, std::ostream& out);
    void powerOffDevice(std::istream& in, std::ostream& out);
    void changeMode(std::istream& in, std::ostream& out);
    void changeState(std::istream& in, std::ostream& out);
    void showManual(std::ostream& out) const;
    void showAbout(std::ostream& out) const;
    void shutdown();
    void logAction(const std::string& message) const;

private:
    IHomeStatusService* m_statusService;
    IDeviceService* m_deviceService;
    IModeService* m_modeService;
    IStateService* m_stateService;
    IShutdownService* m_shutdownService;
    ILogger* m_logger;
};

#endif // DEV1_MSH_FACADE_H
