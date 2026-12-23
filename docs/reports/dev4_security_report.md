# CENG-464 My Sweet Home (MSH) — Developer 4 Module Report

**Developer 4:** Cemal Batuhan Kaya (230201023) | **Branch:** `dev4-security` | **Module:** `modules/dev4_security/` | **Standard:** C++98

---

## 1. Module Scope & Responsibilities

In this project, my part as Developer 4 is to build the security, detection, alarm, and device failure notification parts of the My Sweet Home (MSH) system. This covers **REQ9** and **REQ13 through REQ16**, along with **Scenario steps 25, 26, and 27**. To keep our code clean and prevent conflicts when integrating with the other developers, everything is written in strict C++98 inside the `dev4` namespace and only depends on the shared interfaces (`IDevice.h`, `ILogger.h`, and `Types.h`). All of these components are brought together behind one class called `SecurityManager`, so the rest of the system can trigger events without worrying about internal details.

---

## 2. Low-Level Requirements (LLRs) & HLR Traceability

| LLR ID | Low-Level Requirement Description | HLR Trace |
| :--- | :--- | :--- |
| **LLR-D4-01** | Alarm shall be implemented as a single integrated actuator accessible only via `Alarm::getInstance()` and cannot be duplicated or replaced. | REQ5, Spec 2.4 |
| **LLR-D4-02** | Alarm shall return `isCritical() == true` and reject `powerOff()` requests while remaining powered ON. | REQ6, Spec 2.4 |
| **LLR-D4-03** | WHEN a device fails, `DeviceFailureMonitor` shall set its status to INACTIVE (`setActive(false)`) and notify all attached observers. | REQ9, Scen. 27 |
| **LLR-D4-04** | `UserFailureObserver` shall support three runtime-selectable notification strategies: Log, Alarm, and SMS. | REQ9 |
| **LLR-D4-05** | WHEN failure notification is set to SMS and Light 2 fails, the system shall output `'A SMS is sent (Light 2 failure).'` | REQ9, Scen. 27 |
| **LLR-D4-06** | Failure notifications shall be optional; disabling notifications suppresses alerts while still marking the failed device INACTIVE. | REQ9, Spec 2.4 |
| **LLR-D4-07** | WHEN Camera detects motion while Security System is active, the chain shall trigger Alarm (5s), turn ON active lights (5s), and print `'A call is placed to Police.'` | REQ13, Scen. 26 |
| **LLR-D4-08** | `SecurityLightHandler` shall power ON only active (`isActive() == true`) `DEV_LIGHT` devices and skip broken or removed lights. | REQ13, Scen. 26 |
| **LLR-D4-09** | WHEN Security System is inactive, motion events shall not execute the security escalation chain. | REQ13 |
| **LLR-D4-10** | WHEN Smoke or Gas Detector triggers, `DetectionAlarmHandler` shall activate Alarm for 10s; a user key press within 10s silences Alarm and cuts the chain. | REQ14, Scen. 25 |
| **LLR-D4-11** | IF the user does not close the detection alarm in time, `BlinkingLightHandler` shall toggle active lights ON/OFF at 1-second intervals, interruptible by user acknowledgement. | REQ15 |
| **LLR-D4-12** | IF the user does not acknowledge the blinking lights, `CallFireStationHandler` shall silence Alarm and output `'A call is placed to Fire Station.'` | REQ16 |

---

## 3. UML Class Diagram

![Developer 4 UML Class Diagram](../uml/dev4_security.png)

*Figure 1: Developer 4 UML Class Diagram (`docs/uml/dev4_security.puml` / `.png`) showing pattern stereotypes and shared contract links.*

Looking at the diagram in Figure 1, the module is divided into three main parts and all of them are managed by `SecurityManager` through composition. First, `Alarm` implements the shared `IDevice` interface as a Singleton. Second, `DeviceFailureMonitor` acts as the Subject and keeps a list of `IFailureObserver` pointers, while `UserFailureObserver` holds an `INotificationStrategy` object so we can switch between Log, Alarm, and SMS alerts. Finally, `EmergencyHandler` has a self-referencing pointer to the next handler, which lets us connect the three Security handlers and the three Detection handlers in order.

---

## 4. Design Patterns Usage Details

### 4.1 Singleton Pattern — `Alarm` (`Alarm.h`, `Alarm.cpp`)

```cpp
// Alarm.h & Alarm.cpp — Singleton Pattern (C++98 Meyer's Singleton)
class Alarm : public IDevice {
public:
    static Alarm* getInstance();      // Single global access point
    virtual void powerOff();          // Rejects shutdown (critical device)
    virtual bool isCritical() const { return true; }
    virtual IDevice* clone() const  { return Alarm::getInstance(); }
private:
    Alarm();  ~Alarm();
    Alarm(const Alarm&);              // C++98: disable copy without '= delete'
    Alarm& operator=(const Alarm&);
};

Alarm* Alarm::getInstance() {
    static Alarm instance;            // Created once, auto-cleaned on exit
    return &instance;
}
void Alarm::powerOff() {
    std::cout << "[ALARM] Critical device: Alarm cannot be powered off.\n";
    poweredOn_ = true;
}
```

Let's start with the `Alarm` class. According to the project specification, the alarm is a single built-in actuator in MSH and it cannot be updated, copied, or powered off by the user. So basically, having more than one `Alarm` object in memory would not make sense, which is why I have used the Singleton pattern here. In `Alarm::getInstance()`, a local static instance is created the first time it is called and the same address is returned every time after that. Because C++98 does not support `= delete`, I made the constructor, copy constructor, and assignment operator private so nobody can accidentally duplicate it. Also, `clone()` just returns the same instance and `powerOff()` rejects shutdown requests since `isCritical()` returns true. One of the main advantages of this approach is that static destruction handles cleanup automatically with no memory leaks, though in a multi-threaded C++98 program it would need extra synchronization.

### 4.2 Strategy & Observer Patterns — Device Failure Notification (REQ9)

```cpp
// NotificationStrategies.cpp & FailureMonitor.cpp — Strategy + Observer (REQ9)
void SMSNotificationStrategy::notify(const std::string& label, const std::string&) {
    std::cout << "A SMS is sent (" << label << " failure)." << std::endl;
}

void UserFailureObserver::onDeviceFailed(IDevice* device, const std::string& reason) {
    if (device == NULL || !enabled_ || strategy_ == NULL) return; // Optional toggle
    strategy_->notify(formatDeviceLabel(device), reason);         // Active strategy
}

void DeviceFailureMonitor::reportDeviceFailure(IDevice* device, const std::string& reason) {
    if (device == NULL) return;
    device->setActive(false);                                     // Mark INACTIVE
    for (std::size_t i = 0; i < observers_.size(); ++i)
        observers_[i]->onDeviceFailed(device, reason);            // Notify observers
}
```

For REQ9, whenever a device breaks down, the system needs to mark it as inactive and inform the user through Log, Alarm, or SMS depending on what the user chose. To handle this cleanly, I combined the Observer and Strategy patterns. To explain it simply, `DeviceFailureMonitor` watches for failures: when a device fails, it sets `setActive(false)` and notifies every attached `IFailureObserver`. On the other side, `UserFailureObserver` receives this event and, if notifications are enabled, passes it to the active `INotificationStrategy` (`LogNotificationStrategy`, `AlarmNotificationStrategy`, or `SMSNotificationStrategy`). For example, in Scenario 27 when Light 2 fails and SMS is selected, Light 2 becomes INACTIVE and the screen prints `'A SMS is sent (Light 2 failure).'`. The good thing about this design is strong decoupling—we can add new alert types or turn notifications off completely without touching the monitor class. However, since C++98 has no smart pointers, `UserFailureObserver` has to manually delete the old strategy whenever the user switches types.

### 4.3 Chain of Responsibility Pattern — Security & Detection Systems (REQ13–REQ16)

```cpp
// EmergencyHandler.h & DetectionHandlers.cpp — Chain of Responsibility (REQ13-16)
void EmergencyHandler::handle(EmergencyContext& context) {
    bool continueChain = executeStep(context);
    if (continueChain && !context.interrupted && next_ != NULL)
        next_->handle(context);       // Forward to next handler unless cut
}

bool DetectionAlarmHandler::executeStep(EmergencyContext& context) {
    Alarm::getInstance()->trigger(context.triggerSource + " triggered hazard alert");
    if (InterruptibleTimer::waitInterruptible(durationSeconds_)) { // 10s non-blocking
        Alarm::getInstance()->silence();
        context.interrupted = true;
        return false;                 // User pressed key -> cut chain (Scenario 25)
    }
    return true;                      // Escalate to BlinkingLightHandler (REQ15)
}
```

Both the Security System (REQ13) and the Detection System (REQ14–REQ16) run a sequence of timed actions, so putting everything into one giant `if-else` block would make the code messy and hard to maintain. Instead, I used the Chain of Responsibility pattern with an abstract `EmergencyHandler` base class. Each concrete handler only does one job in `executeStep()` and then passes the `EmergencyContext` to `next_` unless the sequence gets interrupted. For the Security chain (Scenario 26), when the camera detects motion, it runs `SecurityAlarmHandler` (5 seconds), then `SecurityLightHandler` (turns on all active lights for 5 seconds, skipping removed or broken ones), and finally `CallPoliceHandler`. For the Detection chain (Scenario 25), the steps are `DetectionAlarmHandler` (10 seconds), `BlinkingLightHandler` (1-second ON/OFF intervals), and `CallFireStationHandler`. Unlike the security flow, if the user presses any key during the alarm or blinking lights, `context.interrupted` becomes true and the chain stops right there instead of calling the fire station. This makes the flow modular and easy to extend, although splitting it into six small classes adds a bit more boilerplate.

---

## 5. Challenges, C++98 Constraints & Solutions

| Challenge / C++98 Constraint | Implemented Solution |
| :--- | :--- |
| **Non-blocking keyboard interrupt without `std::thread` (C++98)** | Built `InterruptibleTimer` polling in 100 ms steps with `#ifdef _WIN32` (`_kbhit`/`Sleep`) and POSIX (`termios`/`select`/`usleep`), plus deterministic simulation hooks for automated tests. |
| **Preventing object copying without C++11 `= delete`** | Declared copy constructors and `operator=` private without definitions in `Alarm`, `UserFailureObserver`, and `SecurityManager`. |
| **Manual memory management (no smart pointers)** | Enforced strict pointer ownership: `UserFailureObserver` deletes old strategy on switch/destruction; shared `IDevice*`/`ILogger*` pointers are non-owning. |
| **Independent verification before Dev1/Dev2 merge** | Created lightweight `MockDevice` and `MockLogger` classes inside `test_main.cpp` so all Scenarios (25–27) compile and pass standalone. |

---

## 6. Standalone Build, Verification, Git History & AI Usage

### Standalone Build & Test Results

```bash
cmake -S modules/dev4_security -B build_dev4
cmake --build build_dev4
./build_dev4/dev4_security_test
```

![Standalone CMake Build and Test Results](assets/dev4_test_output.png)

*Figure 5: Standalone CMake C++98 build (GCC 15.2.0, `-Wall -Wextra -pedantic`, 0 warnings) and test suite results.*

### Git Commit History (`dev4-security`)

![Git Commit History on dev4-security](assets/dev4_commit_history.png)

*Figure 6: Incremental Git commit history on branch `dev4-security` (Dec 18–20, 2026).*

### AI Usage Declaration

We have used AI at the beginning to divide the project into 4 parts for all the developers to have a fairly balanced workload and distributed it amongst ourselves, also the AI made sure our modules would be compatible and worked when merged so it declared the basic rules for everyone to follow and it built the shared interfaces (`IDevice.h`, `ILogger.h`, and `Types.h`).

Also for this module, I used an AI coding assistant (Antigravity / Gemini) to assist with implementing the code, help verify C++98 rules, debug the cross platform keyboard interrupt timer, generate the PlantUML diagram. Every part of the code was compiled, tested against Scenarios 25–27, reviewed, and committed step by step on the `dev4-security` branch.
