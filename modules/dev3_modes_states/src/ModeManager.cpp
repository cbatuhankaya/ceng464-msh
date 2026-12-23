/**
 * @file ModeManager.cpp
 */
#include "dev3/ModeManager.h"
#include "dev3/ModeStrategies.h"

ModeManager::ModeManager()
    : m_current(NULL), m_logger(NULL)
{
    init();
}

ModeManager::ModeManager(ILogger* logger)
    : m_current(NULL), m_logger(logger)
{
    init();
}

void ModeManager::init()
{
    m_strategies[MODE_NORMAL]  = new NormalMode();
    m_strategies[MODE_EVENING] = new EveningMode();
    m_strategies[MODE_PARTY]   = new PartyMode();
    m_strategies[MODE_CINEMA]  = new CinemaMode();
    m_current = m_strategies[MODE_NORMAL]; // default mode: Normal
}

ModeManager::~ModeManager()
{
    for (int i = 0; i < MODE_COUNT; ++i) {
        delete m_strategies[i];
        m_strategies[i] = NULL;
    }
    m_current = NULL;
}

bool ModeManager::isValidMode(int mode)
{
    return mode >= MODE_NORMAL && mode <= MODE_CINEMA;
}

bool ModeManager::setMode(ModeType mode, const std::vector<IDevice*>& devices)
{
    if (!isValidMode(static_cast<int>(mode))) {
        if (m_logger != NULL) {
            m_logger->log("Mode change rejected: invalid mode");
        }
        return false;
    }
    m_current = m_strategies[mode];
    m_current->apply(devices);
    if (m_logger != NULL) {
        m_logger->log("Mode changed to " + m_current->getName());
    }
    return true;
}

int ModeManager::applyCurrentMode(const std::vector<IDevice*>& devices) const
{
    return m_current->apply(devices);
}

ModeType ModeManager::getCurrentModeType() const
{
    return m_current->getType();
}

std::string ModeManager::getCurrentModeName() const
{
    return m_current->getName();
}

const IModeStrategy* ModeManager::getCurrentStrategy() const
{
    return m_current;
}

bool ModeManager::isLightOn() const { return m_current->isLightOn(); }
bool ModeManager::isTvOn() const    { return m_current->isTvOn(); }
bool ModeManager::isMusicOn() const { return m_current->isMusicOn(); }

void ModeManager::setLogger(ILogger* logger) { m_logger = logger; }
ILogger* ModeManager::getLogger() const      { return m_logger; }

std::string ModeManager::modeTypeToString(ModeType mode)
{
    switch (mode) {
    case MODE_NORMAL:  return "Normal";
    case MODE_EVENING: return "Evening";
    case MODE_PARTY:   return "Party";
    case MODE_CINEMA:  return "Cinema";
    default:           return "Unknown";
    }
}
