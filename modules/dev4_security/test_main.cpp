#include <iostream>
#include <cassert>
#include "Alarm.h"
#include "InterruptibleTimer.h"

using namespace dev4;

static void testAlarmSingletonAndCriticalBehavior() {
    std::cout << "=== Test 1: Alarm Singleton & Critical Device ===" << std::endl;

    Alarm* a1 = Alarm::getInstance();
    Alarm* a2 = Alarm::getInstance();

    // Singleton identity check
    assert(a1 != NULL);
    assert(a1 == a2);
    assert(a1->getType() == DEV_ALARM);
    assert(a1->isCritical() == true);
    assert(a1->isPoweredOn() == true);
    assert(a1->isActive() == true);
    assert(a1->isTriggered() == false);

    // Clone must return the same singleton instance
    IDevice* cloned = a1->clone();
    assert(cloned == a1);

    // Critical device cannot be powered off
    a1->powerOff();
    assert(a1->isPoweredOn() == true);

    // Trigger & silence cycle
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

    // Speed up logical seconds for automated test execution (100 ms = 1 sec)
    InterruptibleTimer::setMillisecondsPerSecond(100);

    // 2a: Full wait without interruption
    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    bool interrupted = InterruptibleTimer::waitInterruptible(2);
    assert(interrupted == false);
    std::cout << "[PASS] Non-interrupted wait completed full duration." << std::endl;

    // 2b: User interrupts after 1 logical second during a 5-second wait
    InterruptibleTimer::setSimulatedInterrupt(true, 1);
    interrupted = InterruptibleTimer::waitInterruptible(5);
    assert(interrupted == true);
    std::cout << "[PASS] Interruptible wait stopped early on user acknowledgement." << std::endl;

    // 2c: Blocking waitSeconds
    InterruptibleTimer::waitSeconds(1);
    std::cout << "[PASS] Blocking waitSeconds completed.\n" << std::endl;

    // Reset defaults
    InterruptibleTimer::setSimulatedInterrupt(false, -1);
    InterruptibleTimer::setMillisecondsPerSecond(1000);
}

int main() {
    std::cout << "==========================================" << std::endl;
    std::cout << "  MSH - Developer 4 (Part 1 Unit Tests)   " << std::endl;
    std::cout << "==========================================\n" << std::endl;

    testAlarmSingletonAndCriticalBehavior();
    testInterruptibleTimer();

    std::cout << "All Part 1 tests PASSED!" << std::endl;
    return 0;
}
