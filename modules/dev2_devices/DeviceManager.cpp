#include "DeviceManager.h"
#include "Device.h"
#include <iostream>
#include <sstream>

DeviceManager::DeviceManager(ILogger* logger)
    : logger_(logger) {
}

DeviceManager::~DeviceManager() {
    for (std::size_t i = 0; i < devices_.size(); ++i) {
        delete devices_[i];
    }
    devices_.clear();
}

void DeviceManager::logMessage(const std::string& message) const {
    if (logger_ != NULL) {
        logger_->log(message);
    }
}

void DeviceManager::setLogger(ILogger* logger) {
    logger_ = logger;
}

int DeviceManager::getNextId(DeviceType type) const {
    std::map<DeviceType, int>::const_iterator it = nextIds_.find(type);
    if (it == nextIds_.end()) {
        return 1;
    }
    return it->second;
}

int DeviceManager::addDevice(IDevice* device) {
    if (device == NULL) {
        logMessage("[DeviceManager] ERROR: Cannot add NULL device.");
        return -1;
    }

    DeviceType type = device->getType();
    int assignedId = device->getId();
    int nextId = getNextId(type);

    if (assignedId <= 0) {
        assignedId = nextId;
        device->setId(assignedId);
        nextIds_[type] = assignedId + 1;
    } else if (assignedId >= nextId) {
        nextIds_[type] = assignedId + 1;
    }

    devices_.push_back(device);

    std::ostringstream oss;
    oss << "[DeviceManager] Added " << Device::typeToString(type)
        << " " << assignedId << " (" << device->getName() << ")";
    logMessage(oss.str());

    return assignedId;
}

std::vector<int> DeviceManager::addClonedDevices(const IDevice* prototype, int count) {
    std::vector<int> createdIds;
    if (prototype == NULL || count <= 0) {
        return createdIds;
    }

    for (int i = 0; i < count; ++i) {
        IDevice* copy = prototype->clone();
        if (copy != NULL) {
            copy->setId(0); // Yeni benzersiz artan ID atanmasini zorla
            int newId = addDevice(copy);
            if (newId > 0) {
                createdIds.push_back(newId);
            }
        }
    }
    return createdIds;
}

std::pair<int, int> DeviceManager::addDetectorPair(const DetectorFactory& factory,
                                                   const std::string& baseName) {
    SmokeDetector* smoke = factory.createSmokeDetector(baseName);
    GasDetector* gas = factory.createGasDetector(baseName);

    int smokeId = addDevice(smoke);
    int gasId = addDevice(gas);

    return std::make_pair(smokeId, gasId);
}

bool DeviceManager::removeDevice(int id) {
    for (std::vector<IDevice*>::iterator it = devices_.begin();
         it != devices_.end(); ++it) {
        if ((*it)->getId() == id) {
            std::ostringstream oss;
            oss << "[DeviceManager] Removed "
                << Device::typeToString((*it)->getType())
                << " " << id << " (" << (*it)->getName() << ")";
            delete *it;
            devices_.erase(it);
            // NOT: nextIds_ azaltilmaz; silinen ID tekrar kullanilmaz!
            logMessage(oss.str());
            return true;
        }
    }
    return false;
}

bool DeviceManager::removeDevice(DeviceType type, int id) {
    for (std::vector<IDevice*>::iterator it = devices_.begin();
         it != devices_.end(); ++it) {
        if ((*it)->getType() == type && (*it)->getId() == id) {
            std::ostringstream oss;
            oss << "[DeviceManager] Removed "
                << Device::typeToString(type)
                << " " << id << " (" << (*it)->getName() << ")";
            delete *it;
            devices_.erase(it);
            // NOT: nextIds_[type] azaltilmaz; silinen ID tekrar kullanilmaz!
            logMessage(oss.str());
            return true;
        }
    }
    return false;
}

IDevice* DeviceManager::getDevice(int id) const {
    for (std::size_t i = 0; i < devices_.size(); ++i) {
        if (devices_[i]->getId() == id) {
            return devices_[i];
        }
    }
    return NULL;
}

IDevice* DeviceManager::getDevice(DeviceType type, int id) const {
    for (std::size_t i = 0; i < devices_.size(); ++i) {
        if (devices_[i]->getType() == type && devices_[i]->getId() == id) {
            return devices_[i];
        }
    }
    return NULL;
}

std::vector<IDevice*> DeviceManager::getDevicesByType(DeviceType type) const {
    std::vector<IDevice*> result;
    for (std::size_t i = 0; i < devices_.size(); ++i) {
        if (devices_[i]->getType() == type) {
            result.push_back(devices_[i]);
        }
    }
    return result;
}

std::vector<IDevice*> DeviceManager::getAllDevices() const {
    return devices_;
}

bool DeviceManager::powerOnInternal(IDevice* device) {
    if (device == NULL) {
        return false;
    }
    device->powerOn();
    std::ostringstream oss;
    oss << Device::typeToString(device->getType()) << " " << device->getId() << " on";
    logMessage("[DeviceManager] " + oss.str());
    return true;
}

bool DeviceManager::powerOffInternal(IDevice* device) {
    if (device == NULL) {
        return false;
    }
    if (device->isCritical()) {
        std::ostringstream oss;
        oss << "WARNING: Critical device cannot be powered off: "
            << Device::typeToString(device->getType()) << " " << device->getId()
            << " (" << device->getName() << ")";
        std::cout << oss.str() << std::endl;
        logMessage("[DeviceManager] " + oss.str());
        return false;
    }
    device->powerOff();
    std::ostringstream oss;
    oss << Device::typeToString(device->getType()) << " " << device->getId() << " off";
    logMessage("[DeviceManager] " + oss.str());
    return true;
}

bool DeviceManager::powerOnDevice(int id) {
    return powerOnInternal(getDevice(id));
}

bool DeviceManager::powerOnDevice(DeviceType type, int id) {
    return powerOnInternal(getDevice(type, id));
}

bool DeviceManager::powerOffDevice(int id) {
    return powerOffInternal(getDevice(id));
}

bool DeviceManager::powerOffDevice(DeviceType type, int id) {
    return powerOffInternal(getDevice(type, id));
}

std::size_t DeviceManager::getDeviceCount() const {
    return devices_.size();
}

std::string DeviceManager::getDeviceSummary(DeviceType type) const {
    std::vector<IDevice*> list = getDevicesByType(type);
    if (list.empty()) {
        return Device::typeToString(type) + " none";
    }
    int onCount = 0;
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (list[i]->isPoweredOn()) {
            ++onCount;
        }
    }
    std::ostringstream oss;
    oss << Device::typeToString(type) << ": "
        << (onCount > 0 ? "on" : "off")
        << " (" << onCount << "/" << list.size() << ")";
    return oss.str();
}

std::string DeviceManager::getAllDevicesStatus() const {
    std::ostringstream oss;
    for (std::size_t i = 0; i < devices_.size(); ++i) {
        oss << "  - " << devices_[i]->getStatusString() << "\n";
    }
    return oss.str();
}
