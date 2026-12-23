#include "DeviceFactory.h"
#include "Light.h"
#include "ChinaLight.h"
#include "ChinaLightAdapter.h"
#include "Camera.h"
#include "SamsungTV.h"
#include "LGTV.h"
#include "SoundSystem.h"

LightFactory::LightFactory(const std::string& color, int illumination)
    : defaultColor_(color),
      defaultIllumination_(illumination) {
}

LightFactory::~LightFactory() {
}

IDevice* LightFactory::createDevice(const std::string& name) const {
    return new Light(name, defaultColor_, defaultIllumination_);
}

ChinaLightFactory::ChinaLightFactory(const std::string& color, int illumination)
    : defaultColor_(color),
      defaultIllumination_(illumination) {
}

ChinaLightFactory::~ChinaLightFactory() {
}

IDevice* ChinaLightFactory::createDevice(const std::string& name) const {
    ChinaLight* raw = new ChinaLight(name, defaultColor_, defaultIllumination_ * 10);
    return new ChinaLightAdapter(raw);
}

CameraFactory::CameraFactory(bool motionDetection, int fps, bool nightVision)
    : defaultMotionDetection_(motionDetection),
      defaultFps_(fps),
      defaultNightVision_(nightVision) {
}

CameraFactory::~CameraFactory() {
}

IDevice* CameraFactory::createDevice(const std::string& name) const {
    return new Camera(name, defaultMotionDetection_, defaultFps_, defaultNightVision_);
}

SamsungTVFactory::SamsungTVFactory(int volume, int channel)
    : defaultVolume_(volume),
      defaultChannel_(channel) {
}

SamsungTVFactory::~SamsungTVFactory() {
}

IDevice* SamsungTVFactory::createDevice(const std::string& name) const {
    return new SamsungTV(name, defaultVolume_, defaultChannel_, true);
}

LGTVFactory::LGTVFactory(int volume, int channel, const std::string& osVersion)
    : defaultVolume_(volume),
      defaultChannel_(channel),
      defaultOsVersion_(osVersion) {
}

LGTVFactory::~LGTVFactory() {
}

IDevice* LGTVFactory::createDevice(const std::string& name) const {
    return new LGTV(name, defaultVolume_, defaultChannel_, defaultOsVersion_);
}

SoundSystemFactory::SoundSystemFactory(int volume, const std::string& source)
    : defaultVolume_(volume),
      defaultSource_(source) {
}

SoundSystemFactory::~SoundSystemFactory() {
}

IDevice* SoundSystemFactory::createDevice(const std::string& name) const {
    return new SoundSystem(name, defaultVolume_, defaultSource_);
}
