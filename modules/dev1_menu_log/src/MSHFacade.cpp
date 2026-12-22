#include "dev1/MSHFacade.h"
#include <istream>
#include <ostream>
#include <cstddef>

MSHFacade::MSHFacade(IHomeStatusService* statusService,
                     IDeviceService* deviceService,
                     IModeService* modeService,
                     IStateService* stateService,
                     IShutdownService* shutdownService,
                     ILogger* logger)
    : m_statusService(statusService),
      m_deviceService(deviceService),
      m_modeService(modeService),
      m_stateService(stateService),
      m_shutdownService(shutdownService),
      m_logger(logger) {}

void MSHFacade::setHomeStatusService(IHomeStatusService* service) {
    m_statusService = service;
}
void MSHFacade::setDeviceService(IDeviceService* service) {
    m_deviceService = service;
}
void MSHFacade::setModeService(IModeService* service) {
    m_modeService = service;
}
void MSHFacade::setStateService(IStateService* service) {
    m_stateService = service;
}
void MSHFacade::setShutdownService(IShutdownService* service) {
    m_shutdownService = service;
}
void MSHFacade::setLogger(ILogger* logger) {
    m_logger = logger;
}

void MSHFacade::getHomeStatus(std::ostream& out) {
    if (m_statusService != NULL) m_statusService->showHomeStatus(out);
    else out << "Home status service is not connected." << std::endl;
}
void MSHFacade::addDevice(std::istream& in, std::ostream& out) {
    if (m_deviceService != NULL) m_deviceService->addDevice(in, out);
    else out << "Device service is not connected." << std::endl;
}
void MSHFacade::removeDevice(std::istream& in, std::ostream& out) {
    if (m_deviceService != NULL) m_deviceService->removeDevice(in, out);
    else out << "Device service is not connected." << std::endl;
}
void MSHFacade::powerOnDevice(std::istream& in, std::ostream& out) {
    if (m_deviceService != NULL) m_deviceService->powerOnDevice(in, out);
    else out << "Device service is not connected." << std::endl;
}
void MSHFacade::powerOffDevice(std::istream& in, std::ostream& out) {
    if (m_deviceService != NULL) m_deviceService->powerOffDevice(in, out);
    else out << "Device service is not connected." << std::endl;
}
void MSHFacade::changeMode(std::istream& in, std::ostream& out) {
    if (m_modeService != NULL) m_modeService->changeMode(in, out);
    else out << "Mode service is not connected." << std::endl;
}
void MSHFacade::changeState(std::istream& in, std::ostream& out) {
    if (m_stateService != NULL) m_stateService->changeState(in, out);
    else out << "State service is not connected." << std::endl;
}
void MSHFacade::showManual(std::ostream& out) const {
    out << "\n------------------ MSH MANUAL ------------------\n"
        << "Type a menu number (or a letter in a submenu), then press Enter.\n"
        << " 1  Get Home Status : mode, state and all devices\n"
        << " 2  Add Device      : L light, D smoke & gas detectors, C camera, T TV\n"
        << "                      (copy configuration when adding multiple units)\n"
        << " 3  Remove Device   : choose the device type, then the device id\n"
        << " 4  Power on        : L, D, C, T or S (sound system), then the id\n"
        << " 5  Power off       : as above; detectors and alarm stay on (critical)\n"
        << " 6  Change Mode     : N normal, E evening, P party, C cinema\n"
        << " 7  Change State    : N normal, H high perf., L low power, S sleep,\n"
        << "                      P previous state (and next if available)\n"
        << " 8  Manual          : this page\n"
        << " 9  About           : product and developers\n"
        << "10  Shutdown        : close the log file and exit\n"
        << "Invalid inputs (non-numeric, out-of-range, trailing chars) are rejected.\n"
        << "The menu is shown again after every operation.\n";
}
void MSHFacade::showAbout(std::ostream& out) const {
    // TODO: replace placeholders with real names and student numbers.
    out << "\n--- About My Sweet Home (MSH) ---\n"
        << "Smart home management system for IoT devices.\n"
        << "CENG-464 Design Patterns with C++ Term Project (C++98)\n"
        << "Developers:\n"
        << "  Integrator  : <name - student no>\n"
        << "  Developer 1 : <name - student no> (Menu, Facade, Command, Logger)\n"
        << "  Developer 2 : <name - student no> (Devices, Factories, Prototype, Adapter)\n"
        << "  Developer 3 : <name - student no> (Modes, States, Memento)\n"
        << "  Developer 4 : <name - student no> (Alarm, Observer, Security & Detection)\n";
}
void MSHFacade::shutdown() {
    if (m_shutdownService != NULL) m_shutdownService->shutdown();
}
void MSHFacade::logAction(const std::string& message) const {
    if (m_logger != NULL) {
        m_logger->log(message);
    } else {
        FileLogger::getInstance().log(message);
    }
}
