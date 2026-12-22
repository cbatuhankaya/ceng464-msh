#include "dev1/FileLogger.h"
#include <ctime>
#include <cstring>

FileLogger::FileLogger() : m_open(false) {}

FileLogger::~FileLogger() {
    close();
}

FileLogger& FileLogger::getInstance() {
    static FileLogger instance;
    return instance;
}

bool FileLogger::open(const std::string& fileName) {
    if (m_file.is_open()) {
        close();
    }
    m_file.clear();
    m_file.open(fileName.c_str(), std::ios::out | std::ios::app);
    m_open = m_file.is_open();
    if (m_open) {
        m_fileName = fileName;
        log("MSH system started");
    } else {
        m_fileName.clear();
    }
    return m_open;
}

void FileLogger::close() {
    if (m_file.is_open()) {
        log("MSH system shutting down");
        m_file.flush();
        m_file.close();
    }
    m_open = false;
}

void FileLogger::log(const std::string& message) {
    if (!m_file.is_open()) {
        return;
    }

    std::time_t now = std::time(NULL);
    std::tm* local = std::localtime(&now);
    char stamp[32];

    if (local != NULL) {
        std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", local);
    } else {
        std::strcpy(stamp, "unknown-time");
    }

    m_file << "[" << stamp << "] " << message << std::endl;
    m_file.flush();
}

bool FileLogger::isOpen() const {
    return m_open;
}

std::string FileLogger::getFileName() const {
    return m_fileName;
}
