#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Dev 1: Menu, Facade, Command, FileLogger
#include "dev1/FileLogger.h"
#include "dev1/MSHFacade.h"
#include "dev1/MenuController.h"
#include "dev1/ServiceInterfaces.h"

// Dev 2: Devices, Factories, Prototype, Adapter, DeviceManager
#include "Camera.h"
#include "ChinaLightAdapter.h"
#include "DetectorFactory.h"
#include "DeviceFactory.h"
#include "DeviceManager.h"
#include "Light.h"
#include "SoundSystem.h"

// Dev 3: Modes (Strategy) & States (State + Memento)
#include "dev3/ModeManager.h"
#include "dev3/StateManager.h"

// Dev 4: Alarm (Singleton), Failure Notification (Observer+Strategy), Security/Detection (CoR)
#include "Alarm.h"
#include "InterruptibleTimer.h"
#include "SecurityManager.h"

namespace {

std::string trim(const std::string& s) {
    std::size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    std::size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string readLine(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        return "";
    }
    return trim(line);
}

char readKeyChar(std::istream& in) {
    std::string line = readLine(in);
    if (line.empty()) {
        return '\0';
    }
    return static_cast<char>(std::toupper(static_cast<unsigned char>(line[0])));
}

int readInt(std::istream& in, int fallback) {
    std::string line = readLine(in);
    if (line.empty()) {
        return fallback;
    }
    std::istringstream iss(line);
    int val = fallback;
    if (!(iss >> val)) {
        return fallback;
    }
    return val;
}

bool readYesNo(std::istream& in, bool defaultYes) {
    char c = readKeyChar(in);
    if (c == 'Y') return true;
    if (c == 'N') return false;
    return defaultYes;
}

bool parseDeviceTypeKey(char key, bool allowSound, DeviceType& outType) {
    switch (key) {
        case 'L': outType = DEV_LIGHT; return true;
        case 'C': outType = DEV_CAMERA; return true;
        case 'T': outType = DEV_TV; return true;
        case 'D': outType = DEV_SMOKE_DETECTOR; return true;
        case 'S':
            if (allowSound) {
                outType = DEV_SOUND;
                return true;
            }
            return false;
        default:
            return false;
    }
}

std::string typeShortState(const DeviceManager& dm, DeviceType type) {
    std::vector<IDevice*> list = dm.getDevicesByType(type);
    if (list.empty()) {
        return "none";
    }
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (list[i] != NULL && list[i]->isPoweredOn()) {
            return "on";
        }
    }
    return "off";
}

} // namespace

/**
 * Integrator Adapter bridging Dev1's MSHFacade service interfaces to
 * Dev2 (DeviceManager), Dev3 (ModeManager & StateManager), and Dev4 (SecurityManager).
 */
class MSHSystemAdapter
    : public IHomeStatusService,
      public IDeviceService,
      public IModeService,
      public IStateService,
      public IShutdownService {
public:
    MSHSystemAdapter(DeviceManager& dm,
                     ModeManager& mm,
                     StateManager& sm,
                     dev4::SecurityManager& sec,
                     ILogger* logger)
        : dm_(dm), mm_(mm), sm_(sm), sec_(sec), logger_(logger) {
        // Initialize default Sound System (Music System OFF in Normal mode, Scenario Step 4)
        SoundSystemFactory soundFactory;
        dm_.addDevice(soundFactory.createDevice("Music System"));
    }

    virtual void showHomeStatus(std::ostream& out) {
        out << "\n--- Home Status ---\n";
        out << "Mode: " << mm_.getCurrentModeName()
            << ", State: " << sm_.getCurrentStateName() << ".";

        std::string lightSt = typeShortState(dm_, DEV_LIGHT);
        std::string camSt = typeShortState(dm_, DEV_CAMERA);
        std::string smokeSt = typeShortState(dm_, DEV_SMOKE_DETECTOR);
        std::string tvSt = typeShortState(dm_, DEV_TV);
        std::string musicSt = typeShortState(dm_, DEV_SOUND);

        if (lightSt != "none") out << " Light " << lightSt << ",";
        if (camSt != "none") out << " Camera " << camSt << ",";
        if (smokeSt != "none") out << " Smoke and Gas Detector " << smokeSt << ",";
        if (tvSt != "none") out << " TV " << tvSt << ",";
        out << " Music System " << (musicSt == "none" ? "off" : musicSt) << ".\n";

        out << "State History: " << sm_.getHistoryString() << "\n";
        out << "Integrated Actuator: " << sec_.getAlarm()->getStatusString() << "\n";
        out << "Devices:\n" << dm_.getAllDevicesStatus() << "\n";
    }

    virtual void addDevice(std::istream& in, std::ostream& out) {
        out << "Select device type to add - (L)ight, Smoke & Gas (D)etectors, (C)amera, (T)V: ";
        char key = readKeyChar(in);

        out << "Enter quantity: ";
        int qty = readInt(in, 1);
        if (qty <= 0) {
            out << "Quantity must be positive.\n";
            return;
        }

        if (key == 'L') {
            out << "Use China connector light (Adapter)? (Y/N, default N): ";
            bool isChina = readYesNo(in, false);
            out << "Light name (default Chandelier): ";
            std::string name = readLine(in);
            if (name.empty()) name = isChina ? "China Light" : "Chandelier";
            out << "Light color (default White): ";
            std::string color = readLine(in);
            if (color.empty()) color = "White";
            out << "Illumination 0-100 (default 80): ";
            int illum = readInt(in, 80);

            IDevice* proto = NULL;
            if (isChina) {
                ChinaLightFactory cf(color, illum);
                proto = cf.createDevice(name);
            } else {
                LightFactory lf(color, illum);
                proto = lf.createDevice(name);
            }

            if (qty == 1) {
                int id = dm_.addDevice(proto);
                out << "Light " << id << " added.\n";
            } else {
                out << "Copy configuration to remaining " << (qty - 1) << " lights? (Y/N): ";
                bool copyCfg = readYesNo(in, true);
                if (copyCfg) {
                    std::vector<int> ids = dm_.addClonedDevices(proto, qty);
                    delete proto;
                    if (!ids.empty()) {
                        out << "Light " << ids.front() << "..." << ids.back() << " added.\n";
                    }
                } else {
                    int firstId = dm_.addDevice(proto);
                    int lastId = firstId;
                    for (int i = 1; i < qty; ++i) {
                        LightFactory lf("White", 80);
                        lastId = dm_.addDevice(lf.createDevice("Light"));
                    }
                    out << "Light " << firstId << "..." << lastId << " added.\n";
                }
            }
        } else if (key == 'C') {
            out << "Motion detection ON? (Y/N, default Y): ";
            bool motion = readYesNo(in, true);
            out << "FPS (default 24): ";
            int fps = readInt(in, 24);
            out << "Night vision ON? (Y/N, default Y): ";
            bool nv = readYesNo(in, true);

            CameraFactory cf(motion, fps, nv);
            IDevice* proto = cf.createDevice("Security Camera");
            if (qty == 1) {
                int id = dm_.addDevice(proto);
                out << "Camera " << id << " added.\n";
            } else {
                out << "Copy configuration to remaining " << (qty - 1) << " cameras? (Y/N): ";
                readYesNo(in, true);
                std::vector<int> ids = dm_.addClonedDevices(proto, qty);
                delete proto;
                if (!ids.empty()) {
                    out << "Camera " << ids.front() << ".." << ids.back() << " added.\n";
                }
            }
        } else if (key == 'T') {
            for (int i = 0; i < qty; ++i) {
                out << "Select TV brand - (S)amsung or (L)G: ";
                char brand = readKeyChar(in);
                if (brand == 'L') {
                    LGTVFactory lgf;
                    int id = dm_.addDevice(lgf.createDevice("LG Smart TV"));
                    out << "LG TV added. (ID: " << id << ")\n";
                } else {
                    SamsungTVFactory sf;
                    int id = dm_.addDevice(sf.createDevice("Samsung Smart TV"));
                    out << "Samsung Smart TV added. (ID: " << id << ")\n";
                }
            }
        } else if (key == 'D') {
            StandardDetectorFactory df;
            for (int i = 0; i < qty; ++i) {
                out << "Detector base name (default S&G Detector): ";
                std::string name = readLine(in);
                if (name.empty()) name = "S&G Detector";
                dm_.addDetectorPair(df, name);
                out << "Smoke and Gas Detector added.\n";
            }
        } else {
            out << "Invalid device type.\n";
        }
    }

    virtual void removeDevice(std::istream& in, std::ostream& out) {
        out << "Select device type to remove - (L)ight, Smoke & Gas (D)etectors, (C)amera, (T)V: ";
        char key = readKeyChar(in);
        DeviceType type = DEV_LIGHT;
        if (!parseDeviceTypeKey(key, false, type)) {
            out << "Invalid device type.\n";
            return;
        }

        printDevicesOfType(type, out);
        out << "Enter device ID to remove: ";
        int id = readInt(in, -1);
        if (type == DEV_SMOKE_DETECTOR) {
            bool sOk = dm_.removeDevice(DEV_SMOKE_DETECTOR, id);
            bool gOk = dm_.removeDevice(DEV_GAS_DETECTOR, id);
            if (sOk || gOk) out << "Smoke and Gas Detector " << id << " removed.\n";
            else out << "Detector ID " << id << " not found.\n";
        } else {
            IDevice* dev = dm_.getDevice(type, id);
            std::string label = (dev != NULL) ? dev->getName() : "Device";
            if (dm_.removeDevice(type, id)) {
                if (type == DEV_LIGHT) out << "Light " << id << " removed.\n";
                else if (type == DEV_TV) out << label << " removed.\n";
                else out << label << " " << id << " removed.\n";
            } else {
                out << "Device ID " << id << " not found.\n";
            }
        }
    }

    virtual void powerOnDevice(std::istream& in, std::ostream& out) {
        out << "Select device type to power ON - (L)ight, (D)etectors, (C)amera, (T)V, (S)ound System: ";
        char key = readKeyChar(in);
        DeviceType type = DEV_LIGHT;
        if (!parseDeviceTypeKey(key, true, type)) {
            out << "Invalid device type.\n";
            return;
        }
        printDevicesOfType(type, out);
        out << "Enter device ID: ";
        int id = readInt(in, -1);
        if (dm_.powerOnDevice(type, id)) {
            out << Device::typeToString(type) << " " << id << " on.\n";
        } else {
            out << "Device ID " << id << " not found.\n";
        }
    }

    virtual void powerOffDevice(std::istream& in, std::ostream& out) {
        out << "Select device type to power OFF - (L)ight, (D)etectors, (C)amera, (T)V, (S)ound System: ";
        char key = readKeyChar(in);
        DeviceType type = DEV_LIGHT;
        if (!parseDeviceTypeKey(key, true, type)) {
            out << "Invalid device type.\n";
            return;
        }
        printDevicesOfType(type, out);
        out << "Enter device ID: ";
        int id = readInt(in, -1);
        IDevice* dev = dm_.getDevice(type, id);
        if (dev == NULL) {
            out << "Device ID " << id << " not found.\n";
        } else if (dev->isCritical()) {
            out << "Critical device (" << dev->getName() << ") cannot be powered off.\n";
        } else if (dm_.powerOffDevice(type, id)) {
            out << Device::typeToString(type) << " " << id << " off.\n";
        }
    }

    virtual void changeMode(std::istream& in, std::ostream& out) {
        out << "Select Mode - (N)ormal, (E)vening, (P)arty, (C)inema: ";
        char key = readKeyChar(in);
        ModeType mode = MODE_NORMAL;
        if (key == 'N') mode = MODE_NORMAL;
        else if (key == 'E') mode = MODE_EVENING;
        else if (key == 'P') mode = MODE_PARTY;
        else if (key == 'C') mode = MODE_CINEMA;
        else {
            out << "Invalid mode selection.\n";
            return;
        }
        if (mm_.setMode(mode, dm_.getAllDevices())) {
            out << "Mode changed to " << mm_.getCurrentModeName() << ".\n";
        }
    }

    virtual void changeState(std::istream& in, std::ostream& out) {
        out << "Select State - (N)ormal, (H)igh Performance, (L)ow Power, (S)leep, (P)revious one: ";
        char key = readKeyChar(in);
        bool ok = false;
        if (key == 'N') ok = sm_.setState(STATE_NORMAL);
        else if (key == 'H') ok = sm_.setState(STATE_HIGH_PERF);
        else if (key == 'L') ok = sm_.setState(STATE_LOW_POWER);
        else if (key == 'S') ok = sm_.setState(STATE_SLEEP);
        else if (key == 'P') ok = sm_.restorePreviousState();
        else {
            out << "Invalid state selection.\n";
            return;
        }
        if (ok) {
            out << "State changed to " << sm_.getCurrentStateName() << ".\n";
        } else {
            out << "State unchanged (already active or no previous state).\n";
        }
    }

    virtual void shutdown() {
        if (logger_ != NULL) {
            logger_->log("MSH System shutdown requested via MSHSystemAdapter.");
        }
    }

private:
    void printDevicesOfType(DeviceType type, std::ostream& out) const {
        std::vector<IDevice*> list = dm_.getDevicesByType(type);
        if (list.empty()) {
            out << "No devices of this type.\n";
            return;
        }
        for (std::size_t i = 0; i < list.size(); ++i) {
            out << "  " << list[i]->getStatusString() << "\n";
        }
    }

    DeviceManager& dm_;
    ModeManager& mm_;
    StateManager& sm_;
    dev4::SecurityManager& sec_;
    ILogger* logger_;
};

/**
 * Executes the complete 31-step MSH Scenario PDF end-to-end across all 4 modules
 * (Dev1 Facade/Logger, Dev2 Devices/Factories/Prototype/Adapter, Dev3 Modes/States/Memento,
 * Dev4 Alarm/Observer/Strategy/Chain of Responsibility).
 */
static int runFull31StepScenario(bool fastMode) {
    std::cout << "========================================================\n";
    std::cout << "  MY SWEET HOME (MSH) - FULL 31-STEP INTEGRATED DEMO    \n";
    std::cout << "========================================================\n";

    FileLogger& logger = FileLogger::getInstance();
    logger.open("msh_scenario_demo.log");

    DeviceManager dm(&logger);
    ModeManager mm(&logger);
    StateManager sm(&logger);
    dev4::SecurityManager sec(&logger);
    MSHSystemAdapter adapter(dm, mm, sm, sec, &logger);
    MSHFacade facade(&adapter, &adapter, &adapter, &adapter, &adapter, &logger);

    if (fastMode) {
        dev4::InterruptibleTimer::setMillisecondsPerSecond(80);
    }

    // Step 1
    std::cout << "\n[Step 1] System starts. Log file created.\n";
    // Step 2: About
    std::cout << "\n[Step 2] Press 9 -> About:\n";
    facade.showAbout(std::cout);
    // Step 3: Manual
    std::cout << "\n[Step 3] Press 8 -> Manual:\n";
    facade.showManual(std::cout);
    // Step 4: Home Status
    std::cout << "\n[Step 4] Press 1 -> Get Home Status:\n";
    facade.getHomeStatus(std::cout);

    // Step 5-6: Add 10 Lights (Prototype clone)
    std::cout << "\n[Step 5-6] Add 10 Lights (Chandelier, White, 80% - Prototype clone):\n";
    LightFactory lightFactory("White", 80);
    IDevice* lightProto = lightFactory.createDevice("Chandelier");
    std::vector<int> lightIds = dm.addClonedDevices(lightProto, 10);
    delete lightProto;
    std::cout << "Light " << lightIds.front() << "..." << lightIds.back() << " added.\n";

    // Step 7-8: Add 4 Cameras (Prototype clone)
    std::cout << "\n[Step 7-8] Add 4 Cameras (Motion ON, 24 FPS, Night Vision Yes):\n";
    CameraFactory camFactory(true, 24, true);
    IDevice* camProto = camFactory.createDevice("Security Camera");
    std::vector<int> camIds = dm.addClonedDevices(camProto, 4);
    delete camProto;
    std::cout << "Camera " << camIds.front() << ".." << camIds.back() << " added.\n";

    // Step 9: Add Samsung TV
    std::cout << "\n[Step 9] Add 1 Samsung TV:\n";
    SamsungTVFactory samsungFactory;
    dm.addDevice(samsungFactory.createDevice("Samsung Smart TV"));
    std::cout << "Samsung Smart TV added.\n";

    // Step 10: Add Smoke & Gas Detector (Abstract Factory)
    std::cout << "\n[Step 10] Add 1 Smoke & Gas Detector pair (Abstract Factory):\n";
    StandardDetectorFactory detFactory;
    dm.addDetectorPair(detFactory, "S&G Detector");
    std::cout << "Smoke and Gas Detector added.\n";

    // Step 11: Add another Samsung TV
    std::cout << "\n[Step 11] Add 1 Samsung TV:\n";
    dm.addDevice(samsungFactory.createDevice("Samsung TV"));
    std::cout << "Samsung added.\n";

    // Step 12: Home Status
    std::cout << "\n[Step 12] Get Home Status:\n";
    facade.getHomeStatus(std::cout);

    // Step 13: Remove TV 1 (Samsung)
    std::cout << "\n[Step 13] Remove TV ID 1:\n";
    dm.removeDevice(DEV_TV, 1);
    std::cout << "Samsung TV removed.\n";

    // Step 14: Add LG TV
    std::cout << "\n[Step 14] Add 1 LG TV:\n";
    LGTVFactory lgFactory;
    dm.addDevice(lgFactory.createDevice("LG Smart TV"));
    std::cout << "LG TV added.\n";

    // Step 15: Remove Light 6
    std::cout << "\n[Step 15] Remove Light ID 6:\n";
    dm.removeDevice(DEV_LIGHT, 6);
    std::cout << "Light 6 removed.\n";

    // Step 16: Home Status
    std::cout << "\n[Step 16] Get Home Status:\n";
    facade.getHomeStatus(std::cout);

    // Step 17-18: Party Mode + Status
    std::cout << "\n[Step 17] Change Mode -> Party:\n";
    mm.setMode(MODE_PARTY, dm.getAllDevices());
    std::cout << "Mode changed to " << mm.getCurrentModeName() << ".\n";
    std::cout << "\n[Step 18] Get Home Status:\n";
    facade.getHomeStatus(std::cout);

    // Step 19-20: Evening Mode + Status
    std::cout << "\n[Step 19] Change Mode -> Evening:\n";
    mm.setMode(MODE_EVENING, dm.getAllDevices());
    std::cout << "Mode changed to " << mm.getCurrentModeName() << ".\n";
    std::cout << "\n[Step 20] Get Home Status:\n";
    facade.getHomeStatus(std::cout);

    // Step 21-24: State Normal -> Sleep -> High Performance -> Previous (Sleep) + Status
    std::cout << "\n[Step 21] Change State -> Sleep:\n";
    sm.setState(STATE_SLEEP);
    std::cout << "State changed to " << sm.getCurrentStateName() << ".\n";

    std::cout << "\n[Step 22] Change State -> High Performance:\n";
    sm.setState(STATE_HIGH_PERF);
    std::cout << "State changed to " << sm.getCurrentStateName() << ".\n";

    std::cout << "\n[Step 23] Change State -> Previous one:\n";
    sm.restorePreviousState();
    std::cout << "State changed to " << sm.getCurrentStateName() << ".\n";

    std::cout << "\n[Step 24] Get Home Status:\n";
    facade.getHomeStatus(std::cout);

    // Step 25: Simulated Event 1 - Smoke Detector (user acknowledges within 10s)
    std::cout << "\n[Step 25] Simulated Event 1: Smoke Detector detects high smoke:\n";
    if (fastMode) {
        dev4::InterruptibleTimer::setSimulatedInterrupt(true, 2);
    }
    sec.triggerSmokeOrGasDetected(dm.getAllDevices(), "Smoke Detector");
    dev4::InterruptibleTimer::setSimulatedInterrupt(false, -1);

    // Step 26: Simulated Event 2 - Camera detects motion (Security System Active)
    std::cout << "\n[Step 26] Simulated Event 2: Camera detects motion (Security System Active):\n";
    sec.triggerMotionDetected(dm.getAllDevices());

    // Step 27: Simulated Event 3 - Light 2 fails (SMS notification -> INACTIVE)
    std::cout << "\n[Step 27] Simulated Event 3: Light 2 fails (SMS notification):\n";
    IDevice* light2 = dm.getDevice(DEV_LIGHT, 2);
    sec.triggerDeviceFailure(light2, NOTIFY_SMS, "Light bulb failed");

    // Step 28: Power off Light 2
    std::cout << "\n[Step 28] Power off Light 2:\n";
    dm.powerOffDevice(DEV_LIGHT, 2);
    std::cout << "Light 2 off.\n";

    // Step 29: Remove Light 2
    std::cout << "\n[Step 29] Remove Light 2:\n";
    dm.removeDevice(DEV_LIGHT, 2);
    std::cout << "Light 2 removed.\n";

    // Step 30: Add China Light (Adapter -> Light 11)
    std::cout << "\n[Step 30] Add 1 Light (China Light via ChinaLightAdapter):\n";
    ChinaLightFactory chinaFactory("WarmWhite", 80);
    int chinaId = dm.addDevice(chinaFactory.createDevice("China LED Light"));
    std::cout << "Light " << chinaId << " added.\n";

    // Step 31: Power on Light 11
    std::cout << "\n[Step 31] Power on Light " << chinaId << ":\n";
    dm.powerOnDevice(DEV_LIGHT, chinaId);
    std::cout << "Light " << chinaId << " on.\n";

    facade.shutdown();
    logger.close();
    std::cout << "\n========================================================\n";
    std::cout << "  ALL 31 SCENARIO STEPS COMPLETED SUCCESSFULLY!         \n";
    std::cout << "========================================================\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--scenario" || arg == "--demo") {
            return runFull31StepScenario(true);
        }
        if (arg == "--demo-realtime") {
            return runFull31StepScenario(false);
        }
    }

    FileLogger& logger = FileLogger::getInstance();
    logger.open("msh_operations.log");

    DeviceManager dm(&logger);
    ModeManager mm(&logger);
    StateManager sm(&logger);
    dev4::SecurityManager sec(&logger);
    MSHSystemAdapter adapter(dm, mm, sm, sec, &logger);
    MSHFacade facade(&adapter, &adapter, &adapter, &adapter, &adapter, &logger);
    MenuController menu(facade);

    menu.run(std::cin, std::cout);
    return 0;
}
