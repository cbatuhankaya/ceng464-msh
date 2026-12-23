/**
 * @file StateHistory.h
 * @brief Memento Caretaker: the "state list" of REQ11 / REQ12.
 *
 * Implemented as a list + cursor (browser history semantics):
 *   push()  : drops entries after the cursor, appends, cursor -> last
 *   back()  : cursor - 1   (Previous)
 *   forward(): cursor + 1  (Next)
 * Entries are never removed by back()/forward(), so after "Previous"
 * the newer state stays stored and can be restored with "Next".
 */
#ifndef DEV3_STATEHISTORY_H
#define DEV3_STATEHISTORY_H

#include <vector>
#include <cstddef>
#include "dev3/StateMemento.h"

class StateHistory {
public:
    StateHistory();

    void push(const StateMemento& memento);

    bool canGoBack() const;
    bool canGoForward() const;

    /** Precondition: canGoBack() / canGoForward(). Returns the new current memento. */
    const StateMemento& back();
    const StateMemento& forward();

    /** Precondition: !empty() */
    const StateMemento& current() const;
    /** Precondition: index < size() */
    const StateMemento& at(std::size_t index) const;

    std::size_t size() const;
    std::size_t cursor() const;
    bool empty() const;
    void clear();

private:
    std::vector<StateMemento> m_list;
    std::size_t m_cursor;
};

#endif // DEV3_STATEHISTORY_H
