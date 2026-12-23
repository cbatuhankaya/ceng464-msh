# Developer 3 – Low Level Requirements (Modes & States)

Module: `modules/dev3_modes_states` Scope: REQ7, REQ11, REQ12, Scenario steps 17–24
Verification: `test/test_main.cpp` (section titles reference the LLR IDs)

| LLR ID | Low Level Requirement | HLR | Class / Method | Verified by |
|---|---|---|---|---|
| LLR-01 | `ModeManager` shall initialize with Normal mode; `getCurrentModeType()` shall return `MODE_NORMAL` and `getCurrentModeName()` shall return `"Normal"` before any `setMode()` call. | REQ7 | `ModeManager::ModeManager()` | testDefaults |
| LLR-02 | WHEN `setMode()` is called, the selected strategy shall set Light / TV / Music System (`DEV_SOUND`) power as: Normal = ON/OFF/OFF, Evening = OFF/OFF/OFF, Party = ON/OFF/ON, Cinema = OFF/ON/OFF. | REQ7 | `NormalMode`, `EveningMode`, `PartyMode`, `CinemaMode`, `BaseModeStrategy::apply()` | testModeTable, Scenario 17–20 |
| LLR-03 | In every mode, devices of type `DEV_CAMERA`, `DEV_SMOKE_DETECTOR` and `DEV_GAS_DETECTOR` shall be powered ON (and powered on if found OFF). | REQ7 | `BaseModeStrategy::apply()` | testModeTable, testAlwaysOnAndCritical |
| LLR-04 | A mode strategy shall never call `powerOff()` on a device whose `isCritical()` returns true. | REQ7 | `BaseModeStrategy::setDevicePower()` | testAlwaysOnAndCritical |
| LLR-05 | While applying a mode, devices with `isActive() == false` (broken), `NULL` pointers and device types not controlled by modes (`DEV_ALARM`) shall be skipped without any power call. | REQ7 | `BaseModeStrategy::apply()` | testInactiveAndNullSkipped |
| LLR-06 | `setMode()` shall return false and keep the current mode for an invalid `ModeType`; `applyCurrentMode()` shall re-apply the current mode and return the number of devices whose power changed. | REQ7 | `ModeManager::setMode()`, `ModeManager::applyCurrentMode()` | testInvalidModeAndReapply |
| LLR-07 | `StateManager` shall initialize with Normal state and store Normal as the first entry (index 0) of the state list. | REQ11 | `StateManager::StateManager()` | testDefaults |
| LLR-08 | `StateManager` shall provide four states whose names are `"Normal"`, `"High Performance"`, `"Low Power"`, `"Sleep"`; each state shall provide a non-empty description and a performance profile. `setState()` shall return false for an invalid type or for the already active state. | REQ11 | `ISystemState`, `NormalState`, `HighPerformanceState`, `LowPowerState`, `SleepState`, `StateManager::setState()` | testStateNamesAndProfiles |
| LLR-09 | State changes (set / previous / next) shall not modify any device or the current mode. | REQ11, REQ12 | `StateManager` | testStatesDoNotTouchDevices, Scenario 24 |
| LLR-10 | WHEN the state is changed with `setState()`, a `StateMemento` of the new state shall be appended to `StateHistory`, keeping the previous states stored before it; only `StateManager` shall create or read a memento. | REQ11 | `StateMemento`, `StateHistory::push()`, `StateManager::createMemento()` | testCaretakerDirect, Scenario 21–22 |
| LLR-11 | `restorePreviousState()` shall restore the state stored one position before the current one without deleting newer entries; it shall return false and change nothing when no previous state exists. | REQ12 | `StateManager::restorePreviousState()`, `StateHistory::back()` | testHistoryNavigation, Scenario 23 |
| LLR-12 | `restoreNextState()` shall restore the state stored one position after the current one; it shall return false and change nothing when no next state exists. | REQ12 | `StateManager::restoreNextState()`, `StateHistory::forward()` | testHistoryNavigation |
| LLR-13 | WHEN a new state is set while the cursor is not at the end of the state list, the entries after the cursor shall be discarded before the new memento is appended. | REQ11, REQ12 | `StateHistory::push()` | testHistoryNavigation |
| LLR-14 | IF an `ILogger*` is attached, `ModeManager` shall log `"Mode changed to <Name>"` and `StateManager` shall log `"State changed to <Name>"` after each successful change; failed changes shall not log "changed"; a `NULL` logger shall be safe. | REQ7, REQ11, REQ12 | `ModeManager::setLogger()`, `StateManager::setLogger()` | testLogger |
| LLR-15 | Module classes shall not write to standard output; they shall report results only through return values (`bool`) and name getters (`getCurrentModeName()`, `getCurrentStateName()`), so the Controller formats user messages. | REQ7, REQ11, REQ12 | `ModeManager`, `StateManager` | Code review, test_main prints |
| LLR-16 | `ModeManager` / `StateManager` shall own (create and delete) their strategy / state objects, shall not own or delete the devices passed to them, and shall be non-copyable. | REQ7, REQ11 | ctors / dtors, private copy ctor and `operator=` | Code review, clean run |

## Scenario trace (steps 17–24)

| Step | Call | Expected | Result |
|---|---|---|---|
| 17 | `setMode(MODE_PARTY, devices)` | Light on, TV off, Music on, Camera/Detector on | PASS |
| 18 | status | Mode: Party, State: Normal | PASS |
| 19 | `setMode(MODE_EVENING, devices)` | Light off, TV off, Music off, Camera/Detector on | PASS |
| 20 | status | Mode: Evening, State: Normal | PASS |
| 21 | `setState(STATE_SLEEP)` | list = [Normal, **Sleep**] | PASS |
| 22 | `setState(STATE_HIGH_PERF)` | list = [Normal, Sleep, **High Performance**] | PASS |
| 23 | `restorePreviousState()` | list = [Normal, **Sleep**, High Performance] | PASS |
| 24 | status | Mode: Evening, State: Sleep, Light off | PASS |
