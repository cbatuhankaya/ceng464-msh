#ifndef MSH_DEV4_INOTIFICATION_STRATEGY_H
#define MSH_DEV4_INOTIFICATION_STRATEGY_H

#include <string>
#include "common/Types.h"

namespace dev4 {

/**
 * Strategy Pattern interface for notifying the user when a device fails (REQ9).
 * Concrete strategies: Log, Alarm, and SMS notifications.
 */
class INotificationStrategy {
public:
    virtual ~INotificationStrategy() {}

    virtual void notify(const std::string& deviceLabel, const std::string& reason) = 0;
    virtual NotificationType getType() const = 0;
};

} // namespace dev4

#endif // MSH_DEV4_INOTIFICATION_STRATEGY_H
