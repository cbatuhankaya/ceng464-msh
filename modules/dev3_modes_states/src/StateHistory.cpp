/**
 * @file StateHistory.cpp
 */
#include "dev3/StateHistory.h"

StateHistory::StateHistory()
    : m_list(), m_cursor(0)
{
}

void StateHistory::push(const StateMemento& memento)
{
    if (!m_list.empty() && m_cursor + 1 < m_list.size()) {
        // A new state chosen in the middle of the list discards the "next" branch.
        m_list.erase(m_list.begin() + (m_cursor + 1), m_list.end());
    }
    m_list.push_back(memento);
    m_cursor = m_list.size() - 1;
}

bool StateHistory::canGoBack() const
{
    return !m_list.empty() && m_cursor > 0;
}

bool StateHistory::canGoForward() const
{
    return !m_list.empty() && m_cursor + 1 < m_list.size();
}

const StateMemento& StateHistory::back()
{
    if (canGoBack()) {
        --m_cursor;
    }
    return m_list[m_cursor];
}

const StateMemento& StateHistory::forward()
{
    if (canGoForward()) {
        ++m_cursor;
    }
    return m_list[m_cursor];
}

const StateMemento& StateHistory::current() const
{
    return m_list[m_cursor];
}

const StateMemento& StateHistory::at(std::size_t index) const
{
    return m_list[index];
}

std::size_t StateHistory::size() const   { return m_list.size(); }
std::size_t StateHistory::cursor() const { return m_cursor; }
bool StateHistory::empty() const         { return m_list.empty(); }

void StateHistory::clear()
{
    m_list.clear();
    m_cursor = 0;
}
