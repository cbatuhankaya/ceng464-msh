/**
 * @file StateManager.h
 * @brief State pattern Context + Memento Originator (REQ11, REQ12).
 *
 * - Default state: Normal (stored as the first entry of the state list).
 * - setState() stores the new state in the state list; the previous
 *   state remains stored before it.
 * - restorePreviousState() / restoreNextState() move inside the list
 *   without deleting entries.
 * - Never writes to std::cout. Optional ILogger* receives
 *   "State changed to <Name>" messages.
 */
#ifndef DEV3_STATEMANAGER_H
#define DEV3_STATEMANAGER_H

#include <string>
#include <cstddef>
#include "common/Types.h"
#include "common/ILogger.h"
#include "dev3/ISystemState.h"
#include "dev3/StateMemento.h"
#include "dev3/StateHistory.h"

class StateManager {
public:
    StateManager();
    explicit StateManager(ILogger* logger);
    ~StateManager();

    /**
     * Changes the current state.
     * @return false if the type is invalid or equals the current state
     *         (nothing changes, nothing is stored).
     */
    bool setState(StateType state);

    /** "Previous one" in the menu. @return false if there is no previous state. */
    bool restorePreviousState();
    /** Next state in the list. @return false if there is no next state. */
    bool restoreNextState();

    bool hasPreviousState() const;
    bool hasNextState() const;

    StateType getCurrentStateType() const;
    std::string getCurrentStateName() const;
    const ISystemState* getCurrentState() const;

    /** State list inspection (for status screen / tests). */
    std::size_t getHistorySize() const;
    std::size_t getHistoryIndex() const;
    std::string getHistoryEntryName(std::size_t index) const;
    /** e.g. "[Normal, *Sleep*, High Performance]" (current one marked with *). */
    std::string getHistoryString() const;

    void setLogger(ILogger* logger);
    ILogger* getLogger() const;

    /** "Normal", "High Performance", "Low Power", "Sleep" or "Unknown". */
    static std::string stateTypeToString(StateType state);
    static bool isValidState(int state);

private:
    enum { STATE_COUNT = 4 };

    void init();
    // Memento Originator operations
    StateMemento createMemento() const;
    void restoreFromMemento(const StateMemento& memento);
    void logChange();

    ISystemState* m_states[STATE_COUNT];
    ISystemState* m_current;
    StateHistory m_history;   // Caretaker
    ILogger* m_logger;

    StateManager(const StateManager&);
    StateManager& operator=(const StateManager&);
};

#endif // DEV3_STATEMANAGER_H
