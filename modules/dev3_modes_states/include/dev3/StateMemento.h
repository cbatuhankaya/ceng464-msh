/**
 * @file StateMemento.h
 * @brief Memento pattern: immutable snapshot of the system state (REQ11).
 *
 * Narrow interface: only the Originator (StateManager) can create a
 * memento or read its content. The Caretaker (StateHistory) can only
 * store / copy it.
 */
#ifndef DEV3_STATEMEMENTO_H
#define DEV3_STATEMEMENTO_H

#include "common/Types.h"

class StateManager;

class StateMemento {
public:
    // Copy ctor / assignment are public (implicit) so the caretaker can
    // keep mementos inside a std::vector.

private:
    friend class StateManager;

    explicit StateMemento(StateType state) : m_state(state) {}
    StateType getSavedState() const { return m_state; }

    StateType m_state;
};

#endif // DEV3_STATEMEMENTO_H
