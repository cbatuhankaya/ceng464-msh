#ifndef MSH_DEV2_DEVICE_FACTORY_H
#define MSH_DEV2_DEVICE_FACTORY_H

#include <string>
#include "common/IDevice.h"

// Factory Method Pattern:
// Detector disindaki cihazlarin olusturulmasini alt siniflara devreder.
class DeviceFactory {
public:
    virtual ~DeviceFactory() {}
    virtual IDevice* createDevice(const std::string& name) const = 0;
};

class LightFactory : public DeviceFactory {
private:
    std::string defaultColor_;
    int defaultIllumination_;

public:
    LightFactory(const std::string& color = "White", int illumination = 80);
    virtual ~LightFactory();
    virtual IDevice* createDevice(const std::string& name) const;
};

class ChinaLightFactory : public DeviceFactory {
private:
    std::string defaultColor_;
    int defaultIllumination_;

public:
    ChinaLightFactory(const std::string& color = "WarmWhite", int illumination = 80);
    virtual ~ChinaLightFactory();
    virtual IDevice* createDevice(const std::string& name) const;
};

class CameraFactory : public DeviceFactory {
private:
    bool defaultMotionDetection_;
    int defaultFps_;
    bool defaultNightVision_;

public:
    CameraFactory(bool motionDetection = true,
                  int fps = 24,
                  bool nightVision = true);
    virtual ~CameraFactory();
    virtual IDevice* createDevice(const std::string& name) const;
};

class SamsungTVFactory : public DeviceFactory {
private:
    int defaultVolume_;
    int defaultChannel_;

public:
    SamsungTVFactory(int volume = 20, int channel = 1);
    virtual ~SamsungTVFactory();
    virtual IDevice* createDevice(const std::string& name) const;
};

class LGTVFactory : public DeviceFactory {
private:
    int defaultVolume_;
    int defaultChannel_;
    std::string defaultOsVersion_;

public:
    LGTVFactory(int volume = 20,
                int channel = 1,
                const std::string& osVersion = "webOS 23");
    virtual ~LGTVFactory();
    virtual IDevice* createDevice(const std::string& name) const;
};

class SoundSystemFactory : public DeviceFactory {
private:
    int defaultVolume_;
    std::string defaultSource_;

public:
    SoundSystemFactory(int volume = 30,
                       const std::string& source = "Bluetooth");
    virtual ~SoundSystemFactory();
    virtual IDevice* createDevice(const std::string& name) const;
};

#endif // MSH_DEV2_DEVICE_FACTORY_H
