#ifndef MSH_DEV4_EMERGENCY_HANDLER_H
#define MSH_DEV4_EMERGENCY_HANDLER_H

#include <string>
#include <vector>
#include "common/IDevice.h"
#include "common/ILogger.h"

namespace dev4 {

/**
 * Shared execution context passed along a Chain of Responsibility pipeline
 * for Security System (REQ13) and Detection System (REQ14-16) events.
 */
struct EmergencyContext {
    const std::vector<IDevice*>* devices;
    ILogger* logger;
    std::string triggerSource;
    bool interrupted;
    std::vector<std::string> executedSteps;

    EmergencyContext(const std::vector<IDevice*>* devList,
                     ILogger* logTarget,
                     const std::string& source)
        : devices(devList),
          logger(logTarget),
          triggerSource(source),
          interrupted(false) {}
};

/**
 * Abstract handler for the Chain of Responsibility pattern.
 * Each concrete handler performs one sequential emergency operation
 * and forwards control to the next handler unless interrupted.
 */
class EmergencyHandler {
public:
    EmergencyHandler() : next_(NULL) {}
    virtual ~EmergencyHandler() {}

    void setNext(EmergencyHandler* next) {
        next_ = next;
    }

    EmergencyHandler* getNext() const {
        return next_;
    }

    // Template-style chain dispatcher: runs current step, then forwards if not interrupted
    void handle(EmergencyContext& context) {
        bool continueChain = executeStep(context);
        if (continueChain && !context.interrupted && next_ != NULL) {
            next_->handle(context);
        }
    }

protected:
    // Concrete step logic. Return true to allow chain continuation, false to stop.
    virtual bool executeStep(EmergencyContext& context) = 0;

private:
    EmergencyHandler* next_; // Non-owning pointer
};

} // namespace dev4

#endif // MSH_DEV4_EMERGENCY_HANDLER_H
