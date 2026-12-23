#include <iostream>
#include <sstream>
#include <vector>
#include <cassert>
#include "Alarm.h"
#include "InterruptibleTimer.h"
#include "FailureMonitor.h"
#include "SecurityManager.h"
#include "common/IDevice.h"
#include "common/ILogger.h"

using namespace dev4;

// Minimal mock device for standalone Dev4 tests (no dependency on Dev2)
class MockDevice : public IDevice {
public:
    MockDevice(int id, const std::string& name, DeviceType type, bool poweredOn = true, bool critical = false)
        : id_(id), name_(name), type_(type), poweredOn_(poweredOn), active_(true), critical_(critical) {}

    virtual ~MockDevice() {}
    virtual int getId() const { return id_; }
    virtual void setId(int id) { id_ = id; }
    virtual std::string getName() const { return name_; }
    virtual DeviceType getType() const { return type_; }
    virtual void powerOn() { poweredOn_ = true; }
    virtual void powerOff() { if (!critical_) { poweredOn_ = false; } }
    virtual bool isPoweredOn() const { return poweredOn_; }
    virtual bool isActive() const { return active_; }
    virtual void setActive(bool active) { active_ = active; }
    virtual bool isCritical() const { return critical_; }
    virtual std::string getStatusString() const {
        std::ostringstream oss;
        oss << name_ << " #" << id_
            << " [" << (poweredOn_ ? "ON" : "OFF")
            << ", " << (active_ ? "ACTIVE" : "INACTIVE") << "]";
        return oss.str();
    }
    virtual IDevice* clone() const { return new MockDevice(*this); }

private:
    int id_;
    std::string name_;
    DeviceType type_;
    bool poweredOn_;
    bool active_;
    bool critical_;
};

// Minimal mock logger for standalone Dev4 tests (no dependency on Dev1)
class MockLogger : public ILogger {
public:
    MockLogger() {}
    virtual ~MockLogger() {}
    virtual void log(const std::string& message) {
        messages_.push_back(message);
    }
    std::size_t getCallCount() const { return messages_.size(); }
    std::string getLastMessage() const {
        return messages_.empty() ? "" : messages_.back();
    }

private:
    std::vector<std::string> messages_;
};

static void testAlarmSingletonAndCriticalBehavior() {
    std::cout << "=== Test 1: Alarm Singleton & Critical Device ===" << std::endl;

    Alarm* a1 = Alarm::getInstance();
    Alarm* a2 = Alarm::getInstance();

    assert(a1 != NULL);
    assert(a1 == a2);
    assert(a1->getType() == DEV_ALARM);
    assert(a1->isCritical() == true);
    assert(a1->isPoweredOn() == true);
    assert(a1->isActive() == true);
    assert(a1->isTriggered() == false);

    IDevice* cloned = a1->clone();
    assert(cloned == a1);

    a1->powerOff();
    assert(a1->isPoweredOn() == true);

    a1->trigger("Smoke detected in kitchen");
    assert(a1->isTriggered() == true);
    std::cout << a1->getStatusString() << std::endl;

    a1->silence();
    assert(a1->isTriggered() == false);
    std::cout << a1->getStatusString() << std::endl;

    std::cout << "[PASS] Test 1 passed.\n" << std::endl;
}

static void testInterruptibleTimer() {
    std::cout << "=== Test 2: InterruptibleTimer (C++98) ===" << std::endl;

    InterruptibleTimer::setMillisecondsPerSecond(50);

    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    bool interrupted = InterruptibleTimer::waitInterruptible(2);
    assert(interrupted == false);

    InterruptibleTimer::setSimulatedInterrupt(true, 1);
    interrupted = InterruptibleTimer::waitInterruptible(5);
    assert(interrupted == true);

    InterruptibleTimer::waitSeconds(1);

    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    InterruptibleTimer::setMillisecondsPerSecond(1000);
    std::cout << "[PASS] Test 2 passed.\n" << std::endl;
}

static void testFailureNotificationSubsystem() {
    std::cout << "=== Test 3: Failure Notification (Observer + Strategy) ===" << std::endl;

    MockLogger logger;
    DeviceFailureMonitor monitor;
    UserFailureObserver userObserver(NOTIFY_SMS, true, &logger);
    monitor.attach(&userObserver);

    MockDevice light2(2, "Chandelier", DEV_LIGHT);
    monitor.reportDeviceFailure(&light2, "Bulb burned out");
    assert(light2.isActive() == false);

    userObserver.setNotificationType(NOTIFY_LOG);
    MockDevice camera1(1, "Security Camera", DEV_CAMERA);
    monitor.reportDeviceFailure(&camera1, "Sensor disconnected");
    assert(camera1.isActive() == false);
    assert(logger.getCallCount() == 1);
    assert(logger.getLastMessage().find("Camera 1 failure") != std::string::npos);

    userObserver.setNotificationType(NOTIFY_ALARM);
    MockDevice tv1(1, "Samsung Smart TV", DEV_TV);
    monitor.reportDeviceFailure(&tv1, "Power board error");
    assert(tv1.isActive() == false);
    assert(Alarm::getInstance()->isTriggered() == true);
    Alarm::getInstance()->silence();

    userObserver.setEnabled(false);
    userObserver.setNotificationType(NOTIFY_LOG);
    std::size_t prevLogCount = logger.getCallCount();
    MockDevice light3(3, "Chandelier", DEV_LIGHT);
    monitor.reportDeviceFailure(&light3, "Wiring fault");
    assert(light3.isActive() == false);
    assert(logger.getCallCount() == prevLogCount);

    userObserver.setEnabled(true);
    monitor.detach(&userObserver);
    MockDevice light4(4, "Chandelier", DEV_LIGHT);
    monitor.reportDeviceFailure(&light4, "Detached test");
    assert(light4.isActive() == false);
    assert(logger.getCallCount() == prevLogCount);

    std::cout << "[PASS] Test 3 passed.\n" << std::endl;
}

static void testScenario25DetectionInterrupted() {
    std::cout << "=== Test 4: Scenario 25 - Smoke Detector (Interrupted Within 10s) ===" << std::endl;

    MockLogger logger;
    SecurityManager manager(&logger);

    // Create lights 1..10 (except 6) initially OFF (Evening Mode)
    std::vector<IDevice*> devices;
    for (int id = 1; id <= 10; ++id) {
        if (id == 6) { continue; }
        devices.push_back(new MockDevice(id, "Chandelier", DEV_LIGHT, false));
    }

    // Fast test timing: 1 logical second = 50 ms; user presses key at 2nd second
    InterruptibleTimer::setMillisecondsPerSecond(50);
    InterruptibleTimer::setSimulatedInterrupt(true, 2);

    bool interrupted = manager.triggerSmokeOrGasDetected(devices, "Smoke Detector");
    assert(interrupted == true);
    assert(Alarm::getInstance()->isTriggered() == false);

    // Only Step 1 (DetectionAlarm) should have executed; chain cut before BlinkingLight & Fire Station
    const std::vector<std::string>& steps = manager.getLastExecutedSteps();
    assert(steps.size() == 1);
    assert(steps[0] == "DetectionAlarm");

    for (std::size_t i = 0; i < devices.size(); ++i) {
        delete devices[i];
    }

    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    InterruptibleTimer::setMillisecondsPerSecond(1000);
    std::cout << "[PASS] Test 4 (Scenario 25) passed.\n" << std::endl;
}

static void testDetectionFullEscalationToFireStation() {
    std::cout << "=== Test 5: Detection System Full Escalation (REQ14 -> REQ15 -> REQ16) ===" << std::endl;

    MockLogger logger;
    SecurityManager manager(&logger);

    std::vector<IDevice*> devices;
    devices.push_back(new MockDevice(1, "Chandelier", DEV_LIGHT, false));
    devices.push_back(new MockDevice(2, "Chandelier", DEV_LIGHT, false));

    // Fast test timing: no user interruption -> escalates all the way to Fire Station
    InterruptibleTimer::setMillisecondsPerSecond(30);
    InterruptibleTimer::setSimulatedInterrupt(false, -1);

    bool interrupted = manager.triggerSmokeOrGasDetected(devices, "Gas Detector");
    assert(interrupted == false);
    assert(Alarm::getInstance()->isTriggered() == false);

    const std::vector<std::string>& steps = manager.getLastExecutedSteps();
    assert(steps.size() == 3);
    assert(steps[0] == "DetectionAlarm");
    assert(steps[1] == "BlinkingLight");
    assert(steps[2] == "CallFireStation");
    assert(logger.getLastMessage().find("Fire Station") != std::string::npos);

    for (std::size_t i = 0; i < devices.size(); ++i) {
        delete devices[i];
    }

    InterruptibleTimer::setMillisecondsPerSecond(1000);
    std::cout << "[PASS] Test 5 (Detection Full Escalation) passed.\n" << std::endl;
}

static void testScenario26SecuritySystemAndScenario27Failure() {
    std::cout << "=== Test 6: Scenario 26 - Camera Motion (Security System) & Scenario 27 ===" << std::endl;

    MockLogger logger;
    SecurityManager manager(&logger);

    // Setup matching Scenario 24-26: Lights 1..10 (except 6) initially OFF (Evening Mode)
    std::vector<IDevice*> devices;
    MockDevice* light2 = NULL;
    for (int id = 1; id <= 10; ++id) {
        if (id == 6) { continue; }
        MockDevice* light = new MockDevice(id, "Chandelier", DEV_LIGHT, false);
        if (id == 2) { light2 = light; }
        devices.push_back(light);
    }

    InterruptibleTimer::setMillisecondsPerSecond(40);

    // 6a: Security System inactive -> should not run chain
    manager.setSecurityActive(false);
    assert(manager.triggerMotionDetected(devices) == false);
    assert(manager.getLastExecutedSteps().empty());

    // 6b: Scenario 26 - Security System active -> Alarm (5s) -> Lights 1..10 (except 6) ON (5s) -> Police
    manager.setSecurityActive(true);
    assert(manager.triggerMotionDetected(devices) == true);

    const std::vector<std::string>& steps = manager.getLastExecutedSteps();
    assert(steps.size() == 3);
    assert(steps[0] == "SecurityAlarm");
    assert(steps[1] == "SecurityLight");
    assert(steps[2] == "CallPolice");
    assert(logger.getLastMessage().find("Police") != std::string::npos);

    // Verify all 9 lights (1..10 except 6) were powered ON
    for (std::size_t i = 0; i < devices.size(); ++i) {
        assert(devices[i]->isPoweredOn() == true);
    }

    // 6c: Scenario 27 via SecurityManager - Light 2 fails with SMS notification
    assert(light2 != NULL);
    manager.triggerDeviceFailure(light2, NOTIFY_SMS, "Hardware failure");
    assert(light2->isActive() == false);

    for (std::size_t i = 0; i < devices.size(); ++i) {
        delete devices[i];
    }

    InterruptibleTimer::setMillisecondsPerSecond(1000);
    std::cout << "[PASS] Test 6 (Scenarios 26 & 27) passed.\n" << std::endl;
}

int main() {
    std::cout << "================================================" << std::endl;
    std::cout << "  MSH - Developer 4 (Full Standalone Test Suite)" << std::endl;
    std::cout << "================================================\n" << std::endl;

    testAlarmSingletonAndCriticalBehavior();
    testInterruptibleTimer();
    testFailureNotificationSubsystem();
    testScenario25DetectionInterrupted();
    testDetectionFullEscalationToFireStation();
    testScenario26SecuritySystemAndScenario27Failure();

    std::cout << "ALL Developer 4 standalone tests PASSED!" << std::endl;
    return 0;
}
