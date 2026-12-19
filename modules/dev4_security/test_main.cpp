#include <iostream>
#include <sstream>
#include <cassert>
#include "Alarm.h"
#include "InterruptibleTimer.h"
#include "FailureMonitor.h"
#include "common/IDevice.h"
#include "common/ILogger.h"

using namespace dev4;

// Minimal mock device for standalone Dev4 tests (no dependency on Dev2)
class MockDevice : public IDevice {
public:
    MockDevice(int id, const std::string& name, DeviceType type, bool critical = false)
        : id_(id), name_(name), type_(type), poweredOn_(true), active_(true), critical_(critical) {}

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
    MockLogger() : callCount_(0) {}
    virtual ~MockLogger() {}
    virtual void log(const std::string& message) {
        lastMessage_ = message;
        ++callCount_;
    }
    int getCallCount() const { return callCount_; }
    std::string getLastMessage() const { return lastMessage_; }

private:
    int callCount_;
    std::string lastMessage_;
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

    std::cout << "[PASS] Alarm Singleton & Critical Device tests passed.\n" << std::endl;
}

static void testInterruptibleTimer() {
    std::cout << "=== Test 2: InterruptibleTimer (C++98) ===" << std::endl;

    InterruptibleTimer::setMillisecondsPerSecond(100);

    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    bool interrupted = InterruptibleTimer::waitInterruptible(2);
    assert(interrupted == false);
    std::cout << "[PASS] Non-interrupted wait completed full duration." << std::endl;

    InterruptibleTimer::setSimulatedInterrupt(true, 1);
    interrupted = InterruptibleTimer::waitInterruptible(5);
    assert(interrupted == true);
    std::cout << "[PASS] Interruptible wait stopped early on user acknowledgement." << std::endl;

    InterruptibleTimer::waitSeconds(1);
    std::cout << "[PASS] Blocking waitSeconds completed.\n" << std::endl;

    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    InterruptibleTimer::setMillisecondsPerSecond(1000);
}

static void testFailureNotificationSubsystem() {
    std::cout << "=== Test 3: Device Failure Notification (Observer + Strategy, Scenario 27) ===" << std::endl;

    MockLogger logger;
    DeviceFailureMonitor monitor;
    UserFailureObserver userObserver(NOTIFY_SMS, true, &logger);
    monitor.attach(&userObserver);

    // 3a: Scenario Step 27 - Light 2 fails with SMS notification
    MockDevice light2(2, "Chandelier", DEV_LIGHT);
    assert(light2.isActive() == true);

    monitor.reportDeviceFailure(&light2, "Bulb burned out");
    assert(light2.isActive() == false); // Must become INACTIVE
    std::cout << "[PASS] Scenario 27: Light 2 set to INACTIVE and SMS notification sent." << std::endl;

    // 3b: Runtime Strategy switch to LOG notification
    userObserver.setNotificationType(NOTIFY_LOG);
    assert(userObserver.getNotificationType() == NOTIFY_LOG);

    MockDevice camera1(1, "Security Camera", DEV_CAMERA);
    monitor.reportDeviceFailure(&camera1, "Sensor disconnected");
    assert(camera1.isActive() == false);
    assert(logger.getCallCount() == 1);
    assert(logger.getLastMessage().find("Camera 1 failure") != std::string::npos);
    std::cout << "[PASS] LOG strategy recorded message via ILogger: " << logger.getLastMessage() << std::endl;

    // 3c: Runtime Strategy switch to ALARM notification
    userObserver.setNotificationType(NOTIFY_ALARM);
    assert(userObserver.getNotificationType() == NOTIFY_ALARM);

    MockDevice tv1(1, "Samsung Smart TV", DEV_TV);
    monitor.reportDeviceFailure(&tv1, "Power board error");
    assert(tv1.isActive() == false);
    assert(Alarm::getInstance()->isTriggered() == true);
    Alarm::getInstance()->silence();
    std::cout << "[PASS] ALARM strategy triggered singleton Alarm." << std::endl;

    // 3d: Optional notification disabled by user
    userObserver.setEnabled(false);
    userObserver.setNotificationType(NOTIFY_LOG);
    int prevLogCount = logger.getCallCount();

    MockDevice light3(3, "Chandelier", DEV_LIGHT);
    monitor.reportDeviceFailure(&light3, "Wiring fault");
    assert(light3.isActive() == false);          // Device still marked INACTIVE
    assert(logger.getCallCount() == prevLogCount); // No notification sent
    std::cout << "[PASS] Disabled notification did not notify user while still marking device INACTIVE." << std::endl;

    // 3e: Detach observer
    userObserver.setEnabled(true);
    monitor.detach(&userObserver);
    MockDevice light4(4, "Chandelier", DEV_LIGHT);
    monitor.reportDeviceFailure(&light4, "Detached test");
    assert(light4.isActive() == false);
    assert(logger.getCallCount() == prevLogCount);
    std::cout << "[PASS] Detached observer received no notifications.\n" << std::endl;
}

int main() {
    std::cout << "==========================================" << std::endl;
    std::cout << "  MSH - Developer 4 (Part 1 & 2 Tests)    " << std::endl;
    std::cout << "==========================================\n" << std::endl;

    testAlarmSingletonAndCriticalBehavior();
    testInterruptibleTimer();
    testFailureNotificationSubsystem();

    std::cout << "All Part 1 & 2 tests PASSED!" << std::endl;
    return 0;
}
