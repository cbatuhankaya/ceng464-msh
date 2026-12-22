#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "common/IDevice.h"
#include "common/ILogger.h"
#include "common/Types.h"

#include "Camera.h"
#include "ChinaLight.h"
#include "ChinaLightAdapter.h"
#include "DetectorFactory.h"
#include "Device.h"
#include "DeviceFactory.h"
#include "DeviceManager.h"
#include "GasDetector.h"
#include "LGTV.h"
#include "Light.h"
#include "SamsungTV.h"
#include "SmokeDetector.h"
#include "SoundSystem.h"
#include "TV.h"

class ConsoleMockLogger : public ILogger {
private:
    std::vector<std::string> logs_;

public:
    virtual ~ConsoleMockLogger() {}
    virtual void log(const std::string& message) {
        logs_.push_back(message);
    }

    std::size_t getCount() const {
        return logs_.size();
    }

    bool contains(const std::string& keyword) const {
        for (std::size_t i = 0; i < logs_.size(); ++i) {
            if (logs_[i].find(keyword) != std::string::npos) {
                return true;
            }
        }
        return false;
    }
};

static void testScenario5To15And28To31() {
    std::cout << "=== [TEST 1] Senaryo Adimlari 5-15 ve 28-31 ===" << std::endl;

    ConsoleMockLogger logger;
    DeviceManager manager(&logger);

    // Baslangic: Music System (SoundSystem) varsayilan olarak OFF
    SoundSystemFactory soundFactory(35, "Bluetooth");
    IDevice* musicSystem = soundFactory.createDevice("Music System");
    int soundId = manager.addDevice(musicSystem);
    assert(soundId == 1);
    assert(!musicSystem->isPoweredOn());

    // Step 5-6: Light 1 (Chandelier, White, 80%) + Prototype ile Light 2..10
    LightFactory lightFactory("White", 80);
    IDevice* light1 = lightFactory.createDevice("Chandelier");
    int light1Id = manager.addDevice(light1);
    assert(light1Id == 1);
    std::vector<int> clonedLightIds = manager.addClonedDevices(light1, 9);
    assert(clonedLightIds.size() == 9);
    assert(clonedLightIds[0] == 2);
    assert(clonedLightIds[8] == 10);

    // Prototype bagimsizlik kontrolu (Light 2 ayari Light 1'den bagimsiz olmali)
    Light* light2Ptr = dynamic_cast<Light*>(manager.getDevice(DEV_LIGHT, 2));
    assert(light2Ptr != NULL);
    assert(light2Ptr->getName() == "Chandelier");
    assert(light2Ptr->getColor() == "White");
    assert(light2Ptr->getIllumination() == 80);
    assert(light2Ptr->isPoweredOn());
    std::cout << "Light 1...10 added." << std::endl;

    // Step 7-8: Camera 1 (motion: ON, FPS: 24, nightVision: Yes) + Prototype ile Camera 2..4
    CameraFactory cameraFactory(true, 24, true);
    IDevice* cam1 = cameraFactory.createDevice("Security Camera");
    int cam1Id = manager.addDevice(cam1);
    assert(cam1Id == 1);
    std::vector<int> clonedCamIds = manager.addClonedDevices(cam1, 3);
    assert(clonedCamIds.size() == 3);
    assert(clonedCamIds[0] == 2);
    assert(clonedCamIds[2] == 4);

    Camera* cam4Ptr = dynamic_cast<Camera*>(manager.getDevice(DEV_CAMERA, 4));
    assert(cam4Ptr != NULL);
    assert(cam4Ptr->isMotionDetectionEnabled());
    assert(cam4Ptr->getFps() == 24);
    assert(cam4Ptr->hasNightVision());
    assert(cam4Ptr->isPoweredOn());
    std::cout << "Camera 1..4 added." << std::endl;

    // Step 9: Samsung Smart TV (ID 1)
    SamsungTVFactory samsungFactory(25, 5);
    int tv1Id = manager.addDevice(samsungFactory.createDevice("Samsung Smart TV"));
    assert(tv1Id == 1);
    assert(!manager.getDevice(DEV_TV, 1)->isPoweredOn());
    std::cout << "Samsung Smart TV added." << std::endl;

    // Step 10: Smoke & Gas Detector urun ailesi (Abstract Factory)
    StandardDetectorFactory stdDetectorFactory;
    std::pair<int, int> detIds = manager.addDetectorPair(stdDetectorFactory, "S&G Detector");
    assert(detIds.first == 1);  // SmokeDetector 1
    assert(detIds.second == 1); // GasDetector 1
    assert(manager.getDevice(DEV_SMOKE_DETECTOR, 1)->isCritical());
    assert(manager.getDevice(DEV_GAS_DETECTOR, 1)->isCritical());
    assert(manager.getDevice(DEV_SMOKE_DETECTOR, 1)->isPoweredOn());
    assert(manager.getDevice(DEV_GAS_DETECTOR, 1)->isPoweredOn());
    std::cout << "Smoke and Gas Detector added." << std::endl;

    // Step 11: Ikinci Samsung TV (ID 2)
    int tv2Id = manager.addDevice(samsungFactory.createDevice("Samsung Smart TV"));
    assert(tv2Id == 2);
    std::cout << "Samsung added." << std::endl;

    // Step 12: Durum ozeti kontrolu
    std::cout << "[Step 12 Status]" << std::endl;
    std::cout << manager.getDeviceSummary(DEV_LIGHT) << std::endl;
    std::cout << manager.getDeviceSummary(DEV_CAMERA) << std::endl;
    std::cout << manager.getDeviceSummary(DEV_SMOKE_DETECTOR) << std::endl;
    std::cout << manager.getDeviceSummary(DEV_GAS_DETECTOR) << std::endl;
    std::cout << manager.getDeviceSummary(DEV_TV) << std::endl;
    std::cout << manager.getDeviceSummary(DEV_SOUND) << std::endl;

    // Step 13: TV 1 (Samsung) sil
    bool removedTv1 = manager.removeDevice(DEV_TV, 1);
    assert(removedTv1);
    assert(manager.getDevice(DEV_TV, 1) == NULL);
    std::cout << "Samsung TV removed." << std::endl;

    // Step 14: LG TV ekle (ID 3 olmali, silinen 1 tekrar kullanilmamali)
    LGTVFactory lgFactory(20, 1, "webOS 24");
    int tv3Id = manager.addDevice(lgFactory.createDevice("LG OLED TV"));
    assert(tv3Id == 3);
    std::cout << "LG TV added. (ID=" << tv3Id << ")" << std::endl;

    // Step 15: Light 6 sil
    bool removedLight6 = manager.removeDevice(DEV_LIGHT, 6);
    assert(removedLight6);
    assert(manager.getDevice(DEV_LIGHT, 6) == NULL);
    assert(manager.getDevicesByType(DEV_LIGHT).size() == 9);
    std::cout << "Light 6 removed." << std::endl;

    // Step 27 hazirlik: Light 2 bozuldu (INACTIVE)
    manager.getDevice(DEV_LIGHT, 2)->setActive(false);
    assert(!manager.getDevice(DEV_LIGHT, 2)->isActive());
    assert(manager.getDevice(DEV_LIGHT, 2)->getStatusString().find("INACTIVE") != std::string::npos);

    // Step 28: Light 2 kapat
    bool offLight2 = manager.powerOffDevice(DEV_LIGHT, 2);
    assert(offLight2);
    assert(!manager.getDevice(DEV_LIGHT, 2)->isPoweredOn());
    std::cout << "Light 2 off" << std::endl;

    // Step 29: Light 2 sil
    bool removedLight2 = manager.removeDevice(DEV_LIGHT, 2);
    assert(removedLight2);
    assert(manager.getDevice(DEV_LIGHT, 2) == NULL);
    assert(manager.getDevicesByType(DEV_LIGHT).size() == 8);
    std::cout << "Light 2 removed." << std::endl;

    // Step 30: Yeni Light ekle -> ChinaLightAdapter kullanilarak ID 11 olmali!
    ChinaLightFactory chinaFactory("WarmWhite", 75);
    int light11Id = manager.addDevice(chinaFactory.createDevice("China LED Panel"));
    assert(light11Id == 11);
    ChinaLightAdapter* cnAdapter = dynamic_cast<ChinaLightAdapter*>(manager.getDevice(DEV_LIGHT, 11));
    assert(cnAdapter != NULL);
    assert(!cnAdapter->isPoweredOn()); // ChinaLight baslangicta 0V
    assert(cnAdapter->getAdaptee()->getVoltageLevel() == 0);
    assert(cnAdapter->getIllumination() == 75);
    std::cout << "Light 11 added (ChinaLightAdapter)." << std::endl;

    // Step 31: Light 11 ac -> ChinaLight icinde 220V uygulanmis olmali!
    bool onLight11 = manager.powerOnDevice(DEV_LIGHT, 11);
    assert(onLight11);
    assert(cnAdapter->isPoweredOn());
    assert(cnAdapter->getAdaptee()->getVoltageLevel() == 220);
    std::cout << "Light 11 on -> " << cnAdapter->getStatusString() << std::endl;

    // Logger'a kayit dusuldugunu dogrula
    assert(logger.getCount() > 0);
    assert(logger.contains("Light 11 on"));
}

static void testCriticalDevicesCannotBePoweredOff() {
    std::cout << "\n=== [TEST 2] Kritik Cihazlar Kapatilamaz (REQ6) ===" << std::endl;

    ConsoleMockLogger logger;
    DeviceManager manager(&logger);
    IndustrialDetectorFactory indFactory;
    std::pair<int, int> ids = manager.addDetectorPair(indFactory, "Kitchen");

    IDevice* smoke = manager.getDevice(DEV_SMOKE_DETECTOR, ids.first);
    IDevice* gas = manager.getDevice(DEV_GAS_DETECTOR, ids.second);
    assert(smoke != NULL && gas != NULL);

    SmokeDetector* smokePtr = dynamic_cast<SmokeDetector*>(smoke);
    GasDetector* gasPtr = dynamic_cast<GasDetector*>(gas);
    assert(smokePtr->getSensitivity() > 0.90);
    assert(gasPtr->getSensitivity() > 0.90);

    // Kapatma denemesi basarisiz olmali ve cihaz ON kalmali
    assert(!manager.powerOffDevice(DEV_SMOKE_DETECTOR, ids.first));
    assert(smoke->isPoweredOn());

    assert(!manager.powerOffDevice(DEV_GAS_DETECTOR, ids.second));
    assert(gas->isPoweredOn());

    // Dogrudan powerOff() cagrisi da kapatmamali
    smoke->powerOff();
    gas->powerOff();
    assert(smoke->isPoweredOn());
    assert(gas->isPoweredOn());

    assert(logger.contains("WARNING: Critical device cannot be powered off"));
    std::cout << "OK: SmokeDetector ve GasDetector kapatilamadi." << std::endl;
}

static void testAdapterDeepCopyAndPrototype() {
    std::cout << "\n=== [TEST 3] ChinaLightAdapter Deep Copy & Prototype ===" << std::endl;

    ChinaLightAdapter original("CN-SmartLamp", "Blue", 60);
    original.powerOn();
    assert(original.isPoweredOn());
    assert(original.getAdaptee()->getVoltageLevel() == 220);

    IDevice* clonedBase = original.clone();
    ChinaLightAdapter* cloned = dynamic_cast<ChinaLightAdapter*>(clonedBase);
    assert(cloned != NULL);
    assert(cloned->getAdaptee() != original.getAdaptee()); // Farkli pointer (deep copy!)
    assert(cloned->getColor() == "Blue");
    assert(cloned->getIllumination() == 60);
    assert(cloned->isPoweredOn());

    // Klonu degistirmek orijinali etkilememeli
    cloned->powerOff();
    cloned->setColor("Red");
    cloned->setIllumination(30);

    assert(original.isPoweredOn());
    assert(original.getColor() == "Blue");
    assert(original.getIllumination() == 60);

    assert(!cloned->isPoweredOn());
    assert(cloned->getColor() == "Red");
    assert(cloned->getIllumination() == 30);

    delete clonedBase;
    std::cout << "OK: ChinaLightAdapter clone() deep copy basarili." << std::endl;
}

static void testSingleIdApiCompatibility() {
    std::cout << "\n=== [TEST 4] Tek int ID Arayuzu ve Edge Cases ===" << std::endl;

    DeviceManager manager;
    assert(manager.addDevice(NULL) == -1);
    assert(manager.getDevice(999) == NULL);
    assert(!manager.removeDevice(999));
    assert(!manager.powerOnDevice(999));
    assert(!manager.powerOffDevice(999));

    LightFactory lf("Yellow", 50);
    int id1 = manager.addDevice(lf.createDevice("Hallway"));
    assert(id1 == 1);
    assert(manager.getDevice(id1) != NULL);
    assert(manager.powerOffDevice(id1));
    assert(!manager.getDevice(id1)->isPoweredOn());
    assert(manager.powerOnDevice(id1));
    assert(manager.getDevice(id1)->isPoweredOn());
    assert(manager.removeDevice(id1));
    assert(manager.getDeviceCount() == 0);

    // Yeni eklenen Light 2 olmali (1 tekrar kullanilmaz)
    int id2 = manager.addDevice(lf.createDevice("Balcony"));
    assert(id2 == 2);
    assert(manager.getAllDevices().size() == 1);
    std::cout << "OK: Tek int ID uyumlulugu ve sinir durumlari basarili." << std::endl;
}

int main() {
    testScenario5To15And28To31();
    testCriticalDevicesCannotBePoweredOff();
    testAdapterDeepCopyAndPrototype();
    testSingleIdApiCompatibility();

    std::cout << "\n==========================================" << std::endl;
    std::cout << "TUM DEV2 UNIT & SCENARIO TESTLERI GECTI!" << std::endl;
    std::cout << "==========================================" << std::endl;
    return 0;
}
