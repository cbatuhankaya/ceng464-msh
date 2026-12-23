#ifndef MSH_DEV2_DEVICE_MANAGER_H
#define MSH_DEV2_DEVICE_MANAGER_H

#include <map>
#include <string>
#include <utility>
#include <vector>
#include "common/IDevice.h"
#include "common/ILogger.h"
#include "common/Types.h"
#include "DetectorFactory.h"

class DeviceManager {
private:
    std::vector<IDevice*> devices_;
    std::map<DeviceType, int> nextIds_;
    ILogger* logger_;

    // Rule of Three: pointer sahipligi nedeniyle kopyalama engellendi (C++98)
    DeviceManager(const DeviceManager&);
    DeviceManager& operator=(const DeviceManager&);

    void logMessage(const std::string& message) const;
    bool powerOffInternal(IDevice* device);
    bool powerOnInternal(IDevice* device);

public:
    explicit DeviceManager(ILogger* logger = NULL);
    ~DeviceManager();

    void setLogger(ILogger* logger);

    // Cihaz ekleme: Cihazin sahipligini alir ve silinmeyen benzersiz artan ID atar.
    int addDevice(IDevice* device);

    // Prototype Pattern ile toplu cihaz ekleme (ilk cihazin ayarlarini kopyalar)
    std::vector<int> addClonedDevices(const IDevice* prototype, int count);

    // Abstract Factory Pattern ile Smoke + Gas Detector urun ailesini birlikte ekleme
    std::pair<int, int> addDetectorPair(const DetectorFactory& factory,
                                        const std::string& baseName);

    // Ortak arayuz metodlari (tek int ID parametreli)
    bool removeDevice(int id);
    IDevice* getDevice(int id) const;
    bool powerOnDevice(int id);
    bool powerOffDevice(int id);

    // Tur bazli yuklenmis (overloaded) metodlar (Senaryo 13, 15, 28, 29, 31 icin onerilen)
    bool removeDevice(DeviceType type, int id);
    IDevice* getDevice(DeviceType type, int id) const;
    bool powerOnDevice(DeviceType type, int id);
    bool powerOffDevice(DeviceType type, int id);

    std::vector<IDevice*> getDevicesByType(DeviceType type) const;
    std::vector<IDevice*> getAllDevices() const;

    int getNextId(DeviceType type) const;
    std::size_t getDeviceCount() const;

    std::string getDeviceSummary(DeviceType type) const;
    std::string getAllDevicesStatus() const;
};

#endif // MSH_DEV2_DEVICE_MANAGER_H
