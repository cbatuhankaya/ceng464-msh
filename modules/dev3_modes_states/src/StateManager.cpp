/**
 * @file StateManager.cpp
 */
#include "dev3/StateManager.h"
#include "dev3/SystemStates.h"
#include <sstream>

StateManager::StateManager()
    : m_current(NULL), m_history(), m_logger(NULL)
{
    init();
}

StateManager::StateManager(ILogger* logger)
    : m_current(NULL), m_history(), m_logger(logger)
{
    init();
}

void StateManager::init()
{
    m_states[STATE_NORMAL]    = new NormalState();
    m_states[STATE_HIGH_PERF] = new HighPerformanceState();
    m_states[STATE_LOW_POWER] = new LowPowerState();
    m_states[STATE_SLEEP]     = new SleepState();

    m_current = m_states[STATE_NORMAL];  // default state: Normal
    m_history.push(createMemento());     // state list starts with Normal
}

StateManager::~StateManager()
{
    for (int i = 0; i < STATE_COUNT; ++i) {
        delete m_states[i];
        m_states[i] = NULL;
    }
    m_current = NULL;
}

bool StateManager::isValidState(int state)
{
    return state >= STATE_NORMAL && state <= STATE_SLEEP;
}

StateMemento StateManager::createMemento() const
{
    return StateMemento(m_current->getType());
}

void StateManager::restoreFromMemento(const StateMemento& memento)
{
    m_current = m_states[memento.getSavedState()];
}

void StateManager::logChange()
{
    if (m_logger != NULL) {
        m_logger->log("State changed to " + m_current->getName());
    }
}

bool StateManager::setState(StateType state)
{
    if (!isValidState(static_cast<int>(state))) {
        if (m_logger != NULL) {
            m_logger->log("State change rejected: invalid state");
        }
        return false;
    }
    if (state == m_current->getType()) {
        return false; // already in this state, nothing stored
    }
    m_current = m_states[state];
    m_history.push(createMemento());
    logChange();
    return true;
}

bool StateManager::restorePreviousState()
{
    if (!m_history.canGoBack()) {
        return false;
    }
    restoreFromMemento(m_history.back());
    logChange();
    return true;
}

bool StateManager::restoreNextState()
{
    if (!m_history.canGoForward()) {
        return false;
    }
    restoreFromMemento(m_history.forward());
    logChange();
    return true;
}

bool StateManager::hasPreviousState() const { return m_history.canGoBack(); }
bool StateManager::hasNextState() const     { return m_history.canGoForward(); }

StateType StateManager::getCurrentStateType() const
{
    return m_current->getType();
}

std::string StateManager::getCurrentStateName() const
{
    return m_current->getName();
}

const ISystemState* StateManager::getCurrentState() const
{
    return m_current;
}

std::size_t StateManager::getHistorySize() const  { return m_history.size(); }
std::size_t StateManager::getHistoryIndex() const { return m_history.cursor(); }

std::string StateManager::getHistoryEntryName(std::size_t index) const
{
    if (index >= m_history.size()) {
        return "";
    }
    return stateTypeToString(m_history.at(index).getSavedState());
}

std::string StateManager::getHistoryString() const
{
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < m_history.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        if (i == m_history.cursor()) {
            oss << "*" << getHistoryEntryName(i) << "*";
        } else {
            oss << getHistoryEntryName(i);
        }
    }
    oss << "]";
    return oss.str();
}

void StateManager::setLogger(ILogger* logger) { m_logger = logger; }
ILogger* StateManager::getLogger() const      { return m_logger; }

std::string StateManager::stateTypeToString(StateType state)
{
    switch (state) {
    case STATE_NORMAL:    return "Normal";
    case STATE_HIGH_PERF: return "High Performance";
    case STATE_LOW_POWER: return "Low Power";
    case STATE_SLEEP:     return "Sleep";
    default:              return "Unknown";
    }
}
