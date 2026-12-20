/**
 * @file ModeManager.h
 * @brief Context of the Strategy pattern: holds and switches the active mode (REQ7).
 *
 * - Owns the four strategy objects (created in ctor, deleted in dtor).
 * - Does NOT own the devices; it only uses the pointers it receives.
 * - Never writes to std::cout. Optional ILogger* receives
 *   "Mode changed to <Name>" messages.
 */
#ifndef DEV3_MODEMANAGER_H
#define DEV3_MODEMANAGER_H

#include <string>
#include <vector>
#include "common/Types.h"
#include "common/IDevice.h"
#include "common/ILogger.h"
#include "dev3/IModeStrategy.h"

class ModeManager {
public:
    ModeManager();
    explicit ModeManager(ILogger* logger);
    ~ModeManager();

    /**
     * Switches to the given mode and applies it to the devices.
     * @return false if the mode type is invalid (current mode is kept).
     */
    bool setMode(ModeType mode, const std::vector<IDevice*>& devices);

    /** Re-applies the current mode (e.g. after new devices were added). Returns changed count. */
    int applyCurrentMode(const std::vector<IDevice*>& devices) const;

    ModeType getCurrentModeType() const;
    std::string getCurrentModeName() const;
    const IModeStrategy* getCurrentStrategy() const;

    /** Convenience for the status screen ("Music System on/off"). */
    bool isLightOn() const;
    bool isTvOn() const;
    bool isMusicOn() const;

    void setLogger(ILogger* logger);
    ILogger* getLogger() const;

    /** "Normal", "Evening", "Party", "Cinema" or "Unknown". */
    static std::string modeTypeToString(ModeType mode);
    static bool isValidMode(int mode);

private:
    enum { MODE_COUNT = 4 };

    void init();

    IModeStrategy* m_strategies[MODE_COUNT];
    IModeStrategy* m_current;
    ILogger* m_logger;

    // Non-copyable (C++98 idiom: declared private, not defined).
    ModeManager(const ModeManager&);
    ModeManager& operator=(const ModeManager&);
};

#endif // DEV3_MODEMANAGER_H
