#ifndef DEV1_FILE_LOGGER_H
#define DEV1_FILE_LOGGER_H

#include "common/ILogger.h"
#include <fstream>
#include <string>

class FileLogger : public ILogger {
public:
    static FileLogger& getInstance();

    bool open(const std::string& fileName);
    void close();
    void log(const std::string& message);
    bool isOpen() const;
    std::string getFileName() const;

private:
    FileLogger();
    FileLogger(const FileLogger&);
    FileLogger& operator=(const FileLogger&);
    ~FileLogger();

    std::ofstream m_file;
    std::string m_fileName;
    bool m_open;
};

#endif // DEV1_FILE_LOGGER_H
