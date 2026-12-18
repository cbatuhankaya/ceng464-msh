#ifndef MSH_DEV4_INTERRUPTIBLE_TIMER_H
#define MSH_DEV4_INTERRUPTIBLE_TIMER_H

namespace dev4 {

/**
 * Cross-platform C++98 timer utility supporting both blocking waits
 * (Security System) and keyboard-interruptible waits (Detection System).
 */
class InterruptibleTimer {
public:
    // Waits for the specified number of seconds without interruption.
    static void waitSeconds(int seconds);

    // Waits up to 'seconds'. If a key is pressed before time expires,
    // immediately stops waiting and returns true (interrupted).
    // Returns false if the full duration elapsed without user interruption.
    static bool waitInterruptible(int seconds);

    // Millisecond sleep helper (cross-platform C++98).
    static void sleepMilliseconds(int ms);

    // Configures how many real milliseconds equal 1 logical second.
    // Default is 1000 ms (real-time). Lower values speed up automated tests.
    static void setMillisecondsPerSecond(int msPerSecond);
    static int getMillisecondsPerSecond();

    // Enables/disables deterministic simulated key press for automated tests.
    // When enabled, waitInterruptible() simulates a user key press after
    // 'interruptAfterSeconds' logical seconds (if < duration).
    static void setSimulatedInterrupt(bool enabled, int interruptAfterSeconds);

private:
    static bool isKeyPressed();
    static void clearPendingKey();

    static int msPerSecond_;
    static bool simulatedInterruptEnabled_;
    static int simulatedInterruptAfterSec_;
};

} // namespace dev4

#endif // MSH_DEV4_INTERRUPTIBLE_TIMER_H
