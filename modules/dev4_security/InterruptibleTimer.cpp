#include "InterruptibleTimer.h"
#include <iostream>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <unistd.h>
    #include <termios.h>
    #include <sys/select.h>
    #include <cstdio>
#endif

namespace dev4 {

int InterruptibleTimer::msPerSecond_ = 1000;
bool InterruptibleTimer::simulatedInterruptEnabled_ = false;
int InterruptibleTimer::simulatedInterruptAfterSec_ = -1;

void InterruptibleTimer::sleepMilliseconds(int ms) {
    if (ms <= 0) {
        return;
    }
#ifdef _WIN32
    Sleep(static_cast<DWORD>(ms));
#else
    usleep(static_cast<useconds_t>(ms) * 1000);
#endif
}

void InterruptibleTimer::setMillisecondsPerSecond(int msPerSecond) {
    if (msPerSecond > 0) {
        msPerSecond_ = msPerSecond;
    }
}

int InterruptibleTimer::getMillisecondsPerSecond() {
    return msPerSecond_;
}

void InterruptibleTimer::setSimulatedInterrupt(bool enabled, int interruptAfterSeconds) {
    simulatedInterruptEnabled_ = enabled;
    simulatedInterruptAfterSec_ = interruptAfterSeconds;
}

bool InterruptibleTimer::isKeyPressed() {
#ifdef _WIN32
    return _kbhit() != 0;
#else
    struct termios oldt;
    struct termios newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;

    int result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return result > 0;
#endif
}

void InterruptibleTimer::clearPendingKey() {
#ifdef _WIN32
    while (_kbhit()) {
        _getch();
    }
#else
    if (isKeyPressed()) {
        std::getchar();
    }
#endif
}

void InterruptibleTimer::waitSeconds(int seconds) {
    if (seconds <= 0) {
        return;
    }
    for (int i = 0; i < seconds; ++i) {
        sleepMilliseconds(msPerSecond_);
    }
}

bool InterruptibleTimer::waitInterruptible(int seconds) {
    if (seconds <= 0) {
        return false;
    }

    const int pollStepMs = 100;
    int totalMs = seconds * msPerSecond_;
    int elapsedMs = 0;

    if (!simulatedInterruptEnabled_) {
        clearPendingKey();
    }

    while (elapsedMs < totalMs) {
        if (simulatedInterruptEnabled_ &&
            simulatedInterruptAfterSec_ >= 0 &&
            elapsedMs >= simulatedInterruptAfterSec_ * msPerSecond_) {
            std::cout << "[TIMER] User acknowledged (simulated key press)." << std::endl;
            return true;
        }

        if (!simulatedInterruptEnabled_ && isKeyPressed()) {
            clearPendingKey();
            std::cout << "[TIMER] User acknowledged (key pressed)." << std::endl;
            return true;
        }

        int step = (totalMs - elapsedMs < pollStepMs) ? (totalMs - elapsedMs) : pollStepMs;
        sleepMilliseconds(step);
        elapsedMs += step;
    }

    return false;
}

} // namespace dev4
