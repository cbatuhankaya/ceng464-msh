#include "dev1/Command.h"
#include <istream>
#include <ostream>

void GetHomeStatusCommand::execute(MSHFacade& f, std::istream&, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.getHomeStatus(o);
}
std::string GetHomeStatusCommand::getName() const { return "Get Home Status"; }

void AddDeviceCommand::execute(MSHFacade& f, std::istream& i, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.addDevice(i, o);
}
std::string AddDeviceCommand::getName() const { return "Add Device"; }

void RemoveDeviceCommand::execute(MSHFacade& f, std::istream& i, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.removeDevice(i, o);
}
std::string RemoveDeviceCommand::getName() const { return "Remove Device"; }

void PowerOnCommand::execute(MSHFacade& f, std::istream& i, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.powerOnDevice(i, o);
}
std::string PowerOnCommand::getName() const { return "Power on Device"; }

void PowerOffCommand::execute(MSHFacade& f, std::istream& i, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.powerOffDevice(i, o);
}
std::string PowerOffCommand::getName() const { return "Power off Device"; }

void ChangeModeCommand::execute(MSHFacade& f, std::istream& i, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.changeMode(i, o);
}
std::string ChangeModeCommand::getName() const { return "Change Mode"; }

void ChangeStateCommand::execute(MSHFacade& f, std::istream& i, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.changeState(i, o);
}
std::string ChangeStateCommand::getName() const { return "Change State"; }

void ManualCommand::execute(MSHFacade& f, std::istream&, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.showManual(o);
}
std::string ManualCommand::getName() const { return "Manual"; }

void AboutCommand::execute(MSHFacade& f, std::istream&, std::ostream& o) {
    f.logAction("Command executed: " + getName());
    f.showAbout(o);
}
std::string AboutCommand::getName() const { return "About"; }

void ShutdownCommand::execute(MSHFacade& f, std::istream&, std::ostream&) {
    f.logAction("Command executed: " + getName());
    f.shutdown();
}
std::string ShutdownCommand::getName() const { return "Shutdown"; }
