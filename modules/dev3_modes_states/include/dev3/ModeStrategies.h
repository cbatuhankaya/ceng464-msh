/**
 * @file ModeStrategies.h
 * @brief Concrete mode strategies (REQ7).
 *
 *  Mode      | Light | TV  | Music
 *  ----------+-------+-----+------
 *  Normal    |  ON   | OFF | OFF
 *  Evening   |  OFF  | OFF | OFF
 *  Party     |  ON   | OFF | ON
 *  Cinema    |  OFF  | ON  | OFF
 *  (Camera, Smoke & Gas detectors always ON)
 */
#ifndef DEV3_MODESTRATEGIES_H
#define DEV3_MODESTRATEGIES_H

#include "dev3/IModeStrategy.h"

class NormalMode : public BaseModeStrategy {
public:
    NormalMode() {}
    virtual ModeType getType() const { return MODE_NORMAL; }
    virtual std::string getName() const { return "Normal"; }
    virtual bool isLightOn() const { return true; }
    virtual bool isTvOn() const { return false; }
    virtual bool isMusicOn() const { return false; }
};

/** "Night mode" in REQ7 == "Evening" in the menu / scenario. */
class EveningMode : public BaseModeStrategy {
public:
    EveningMode() {}
    virtual ModeType getType() const { return MODE_EVENING; }
    virtual std::string getName() const { return "Evening"; }
    virtual bool isLightOn() const { return false; }
    virtual bool isTvOn() const { return false; }
    virtual bool isMusicOn() const { return false; }
};

class PartyMode : public BaseModeStrategy {
public:
    PartyMode() {}
    virtual ModeType getType() const { return MODE_PARTY; }
    virtual std::string getName() const { return "Party"; }
    virtual bool isLightOn() const { return true; }
    virtual bool isTvOn() const { return false; }
    virtual bool isMusicOn() const { return true; }
};

class CinemaMode : public BaseModeStrategy {
public:
    CinemaMode() {}
    virtual ModeType getType() const { return MODE_CINEMA; }
    virtual std::string getName() const { return "Cinema"; }
    virtual bool isLightOn() const { return false; }
    virtual bool isTvOn() const { return true; }
    virtual bool isMusicOn() const { return false; }
};

#endif // DEV3_MODESTRATEGIES_H
