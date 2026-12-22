#ifndef DEV1_COMMAND_H
#define DEV1_COMMAND_H

#include "dev1/MSHFacade.h"
#include <iosfwd>
#include <string>

class Command {
public:
    virtual ~Command() {}
    virtual void execute(MSHFacade& facade, std::istream& in,
                         std::ostream& out) = 0;
    virtual std::string getName() const = 0;
    virtual bool isExit() const { return false; }
};

class GetHomeStatusCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class AddDeviceCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class RemoveDeviceCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class PowerOnCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class PowerOffCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class ChangeModeCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class ChangeStateCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class ManualCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class AboutCommand : public Command {
public:
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};
class ShutdownCommand : public Command {
public:
    bool isExit() const { return true; }
    void execute(MSHFacade&, std::istream&, std::ostream&);
    std::string getName() const;
};

#endif // DEV1_COMMAND_H
