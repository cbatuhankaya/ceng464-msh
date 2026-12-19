#ifndef MSH_DEV4_IFAILURE_OBSERVER_H
#define MSH_DEV4_IFAILURE_OBSERVER_H

#include <string>
#include "common/IDevice.h"

namespace dev4 {

/**
 * Observer Pattern interface for components reacting to device failures (REQ9).
 */
class IFailureObserver {
public:
    virtual ~IFailureObserver() {}

    virtual void onDeviceFailed(IDevice* device, const std::string& reason) = 0;
};

} // namespace dev4

#endif // MSH_DEV4_IFAILURE_OBSERVER_H
