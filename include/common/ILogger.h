#ifndef MSH_COMMON_ILOGGER_H
#define MSH_COMMON_ILOGGER_H

#include <string>

class ILogger {
public:
    virtual ~ILogger() {}
    virtual void log(const std::string& message) = 0;
};

#endif // MSH_COMMON_ILOGGER_H
