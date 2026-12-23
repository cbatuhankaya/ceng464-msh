# Developer 2 (`modules/dev2_devices`) Documentation and Report Section

**Assigned Role:** Developer 2 — Device Infrastructure, Factories, Configuration Cloning, and China Light Adaptation  
**Scope:** REQ5, REQ6, REQ8, REQ10 | Scenario Steps: 5–15 and 28–31  
**Standard:** ISO C++98 (`-std=c++98 -Wall -Wextra -pedantic`)

---

## 1. Low-Level Requirements (LLR) — HLR Traceability Table

The table below lists the **15 LLR items** belonging to the Developer 2 module along with their corresponding HLR (High-Level Requirements) from the project specification:

| LLR ID | Low-Level Requirement (LLR) Description | Related HLR | Related Class / Method |
| :--- | :--- | :--- | :--- |
| **LLR-D2-01** | All devices in the system shall inherit from the abstract `Device` base class derived from the shared `IDevice` interface and hold `id`, `name`, `type`, `poweredOn`, `active`, and `critical` fields. | REQ5 | `Device` |
| **LLR-D2-02** | The `Light` class shall store `color` and `illumination` (clamped to the 0–100% range) attributes and start powered `ON` by default. | REQ5 | `Light` |
| **LLR-D2-03** | The `Camera` class shall store `motionDetection` (bool), `fps` (positive integer), and `nightVision` (bool) attributes and start powered `ON` by default. | REQ5 | `Camera` |
| **LLR-D2-04** | `SamsungTV` (`smartHubEnabled`) and `LGTV` (`webOsVersion`) subclasses shall inherit from the abstract `TV` base class; TV devices shall start powered `OFF` by default. | REQ5 | `TV`, `SamsungTV`, `LGTV` |
| **LLR-D2-05** | The `SoundSystem` (Music System) class shall store `volume` (0–100) and `source` information and start powered `OFF` by default. | REQ5 | `SoundSystem` |
| **LLR-D2-06** | `SmokeDetector` and `GasDetector` shall be implemented as separate classes, but created together as a single product family (`addDetectorPair`) via `DetectorFactory` (Abstract Factory). | REQ5, REQ8 | `SmokeDetector`, `GasDetector`, `DetectorFactory`, `StandardDetectorFactory`, `IndustrialDetectorFactory` |
| **LLR-D2-07** | All non-detector devices (`Light`, `ChinaLightAdapter`, `Camera`, `SamsungTV`, `LGTV`, `SoundSystem`) shall be instantiated via `DeviceFactory` subclasses (Factory Method). | REQ5, REQ8 | `DeviceFactory` and subclasses |
| **LLR-D2-08** | The incompatible third-party `ChinaLight` class (`supplyVoltage`, `getLumens`, `getTintCode`, `checkHardwareOk`) shall be adapted to the `Light` / `IDevice` interface through `ChinaLightAdapter` (Scenarios 30–31). | REQ5, REQ8 | `ChinaLight`, `ChinaLightAdapter` |
| **LLR-D2-09** | `DeviceManager` shall power devices on and off via `powerOnDevice` and `powerOffDevice`; it shall reject powering off critical devices (`isCritical() == true`, such as `DEV_SMOKE_DETECTOR` and `DEV_GAS_DETECTOR`), print a console warning, and log the attempt. | REQ6 | `Device::powerOff`, `DeviceManager::powerOffDevice` |
| **LLR-D2-10** | `DeviceManager::addDevice` shall assign unique incrementing IDs per device type (`std::map<DeviceType, int>`) starting from 1. | REQ8 | `DeviceManager::addDevice`, `DeviceManager::getNextId` |
| **LLR-D2-11** | When `DeviceManager::removeDevice` removes a device from the system, it shall release its memory with `delete` while **never decrementing** the counter (`nextIds_`) (e.g., after removing Light 6 and Light 2, the next added light must be Light 11; after removing TV 1, the next added TV must be TV 3). | REQ8 | `DeviceManager::removeDevice` |
| **LLR-D2-12** | When adding multiple devices (e.g., 10 Lights or 4 Cameras), the configuration of the first device shall be copied to the subsequent devices using `IDevice::clone()` (Prototype Pattern), assigning each clone a new unique ID. | REQ10 | `IDevice::clone`, `DeviceManager::addClonedDevices` |
| **LLR-D2-13** | Calling `ChinaLightAdapter::clone()` shall deep-copy the wrapped `ChinaLight*` object so that color, lumen, or voltage modifications on a clone do not affect the original device. | REQ10 | `ChinaLightAdapter` |
| **LLR-D2-14** | `DeviceManager` shall provide `getDevice`, `getDevicesByType`, and `getAllDevices` so other modules (Dev 1 Menu/Status, Dev 3 Mode/State, Dev 4 Security/Detection) can access devices polymorphically via `IDevice*`. | REQ5, REQ6, REQ8 | `DeviceManager` |
| **LLR-D2-15** | In failure scenarios (Scenarios 27–28), devices shall support being marked `INACTIVE` via `setActive(false)` and reflect this status in `getStatusString()`. | REQ5, REQ6 | `Device::setActive`, `Device::getStatusString`, `ChinaLightAdapter::setActive` |

---

## 2. Report Section (Design Patterns & Technical Decisions)

### 2.1. Design Patterns Used and Selection Rationale

1. **Factory Method Pattern (`DeviceFactory`)**
   - **Where used:** `LightFactory`, `ChinaLightFactory`, `CameraFactory`, `SamsungTVFactory`, `LGTVFactory`, `SoundSystemFactory`.
   - **Why chosen:** When a new device brand or model (for example, `SonyTV` or a new type of light in the future) is added, we only need to add a new factory subclass instead of modifying client code (`DeviceManager` or Dev 1 menu code), satisfying the Open/Closed Principle. It also centralizes instantiation details for brand variants such as `SamsungTV` and `LGTV` inheriting from the `TV` base class.

2. **Abstract Factory Pattern (`DetectorFactory`)**
   - **Where used:** `DetectorFactory`, `StandardDetectorFactory`, `IndustrialDetectorFactory` -> `SmokeDetector` and `GasDetector`.
   - **Why chosen:** The project specification (Section 2.4) explicitly requires smoke and gas detectors to be **implemented as separate classes** while being **created together as a product family**. With Abstract Factory, both standard residential (`StandardDetectorFactory`) and high-sensitivity industrial (`IndustrialDetectorFactory`) detector pairs are created as a matched family in a single call (`addDetectorPair`).

3. **Prototype Pattern (`clone()`)**
   - **Where used:** `IDevice::clone()` across all concrete device classes (`Light`, `ChinaLightAdapter`, `Camera`, `SamsungTV`, `LGTV`, `SoundSystem`, `SmokeDetector`, `GasDetector`) + `DeviceManager::addClonedDevices`.
   - **Why chosen:** In Scenarios 5–8, when the user adds 10 `Light` devices or 4 `Camera` devices, instead of re-entering every parameter, the system copies the configuration of the first device (REQ10). Through `clone()`, `DeviceManager` creates polymorphic copies without knowing the concrete subclass. The `Device` copy constructor intentionally resets `id_` to `0` so `DeviceManager` assigns a new unique ID to each copy.

4. **Adapter Pattern — Object Adapter (`ChinaLightAdapter`)**
   - **Where used:** `ChinaLight` (Adaptee) -> `ChinaLightAdapter` (Adapter) -> `Light` / `IDevice` (Target).
   - **Why chosen:** In Scenario 30, a China-manufactured light with a different connector than existing lights is added to the system. The `ChinaLight` class does not implement `IDevice`; it uses voltage (`supplyVoltage(220)`/`0`) for power, lumens (`0–1000`) for brightness, and `tintCode` for color. Using the Object Adapter approach, `ChinaLight` is wrapped inside `ChinaLightAdapter` via composition while inheriting from `Light`. This allows the China light to be integrated as Light 11 without changing a single line of existing `Light` / `IDevice` code, applying 220V when `powerOnDevice(DEV_LIGHT, 11)` is called in Scenario 31.

### 2.2. Key Design Decisions

- **Type-Based Unique & Non-Reusable ID Counter:**  
  In the Scenario PDF, Light IDs progress as `1..10` (becoming `11` after 6 and 2 are removed), Camera IDs as `1..4`, and TV IDs as `1, 2` (becoming `3` for LG TV after 1 is removed). Therefore, `DeviceManager` maintains `std::map<DeviceType, int> nextIds_` and never decrements the counter inside `removeDevice`.
- **Overloaded API Design (Integration Safety):**  
  In addition to the single `int id` methods in the shared contract (`removeDevice(int)`, `getDevice(int)`, `powerOnDevice(int)`, `powerOffDevice(int)`), `DeviceType`-qualified overloads (`removeDevice(DeviceType, int)`, etc.) were added for menu operations that first select a device type (Scenarios 13, 15, 28, 29, and 31).
- **Protection of Critical Devices:**  
  `SmokeDetector` and `GasDetector` initialize with `critical_ = true` and `poweredOn_ = true` in their constructors. Protection is enforced at both `Device::powerOff()` and `DeviceManager::powerOffDevice()` levels.
- **Optional `ILogger` via Dependency Injection:**  
  `DeviceManager` accepts Dev 1's `ILogger*` via its constructor or `setLogger()`. Standalone tests inject a `ConsoleMockLogger`, while `NULL` is also handled safely.

### 2.3. C++98 Challenges and Solutions

| C++98 Challenge Faced | Implemented Solution |
| :--- | :--- |
| No `nullptr` keyword | Used `NULL` for all pointer initializations and checks. |
| No `std::to_string()` function | Used `<sstream>` (`std::ostringstream`) inside `Device::intToString` / `doubleToString` and status formatting methods. |
| No smart pointers (`unique_ptr` / `shared_ptr`) | Ownership is clearly defined in `DeviceManager` and `ChinaLightAdapter`. `DeviceManager`'s destructor deletes all elements in `devices_` and disables copying via **Rule of Three** private declarations (preventing double-free). `ChinaLightAdapter` performs a **deep copy** of `ChinaLight` in its copy constructor and exception-safe assignment operator. |
| Prohibition of `override`, `final`, `auto`, `enum class`, and range-based `for` | All loops use classic indices or `std::vector<IDevice*>::iterator` / `std::map<DeviceType, int>::const_iterator`; virtual signatures match base declarations exactly. |
| `std::size_t` / `int` signedness warnings (`-Wall -Wextra`) | Loop counters use `std::size_t` so the code compiles with zero warnings even under `-pedantic`. |
| Legacy MinGW 32-bit (GCC 6.3.0) `cwchar` / `cwctype` header issue under `-std=c++98` | For that compiler's known `__STRICT_ANSI__` header quirk, `-std=c++98 -U__STRICT_ANSI__` can be used on MinGW 6.3.0; on Linux/macOS/MinGW-w64, plain `-std=c++98` builds cleanly. |

---

## 3. Standalone Build and Test Commands

### With CMake (recommended):
```bash
cd modules/dev2_devices
mkdir build && cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

### Directly with `g++`:
```bash
g++ -std=c++98 -Wall -Wextra -pedantic \
    -I include -I modules/dev2_devices \
    modules/dev2_devices/*.cpp \
    -o test_dev2_devices
./test_dev2_devices
```

---

## 4. Git Branch and Commit History Summary (`dev2-devices`)

All Developer 2 commits were pushed incrementally to the `dev2-devices` branch:

1. `feat(dev2): add Device base class and Light, Camera, TV, SoundSystem classes`
2. `feat(dev2): implement ChinaLight adaptee and ChinaLightAdapter (Adapter pattern)`
3. `feat(dev2): add SmokeDetector, GasDetector and DetectorFactory (Abstract Factory)`
4. `feat(dev2): add DeviceFactory concrete creators (Factory Method pattern)`
5. `feat(dev2): implement DeviceManager with Prototype cloning and monotonic IDs`
6. `test(dev2): add standalone CMakeLists.txt and scenario 5-15, 28-31 tests`
7. `docs(dev2): add PlantUML class diagram, 15 LLRs and report section`
