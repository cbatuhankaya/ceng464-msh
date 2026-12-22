# Developer 1 Report — Menu, Keyboard Interaction & Logging (`modules/dev1_menu_log`)

## Scope
This module implements the MSH main menu (1–10), keyboard interaction with input validation, Manual and About screens, command dispatch, the facade boundary to other modules, and persistent timestamped operation logging (**REQ1, REQ2, REQ3, REQ4**).

## Design Patterns Used

### 1. Singleton — `FileLogger`
- **Where:** `include/dev1/FileLogger.h`, `src/FileLogger.cpp`
- **Why chosen:** The system requires a single persistent log file opened at startup, appended across all modules, and closed at shutdown without interleaving handles.
- **Implementation:** C++98 Meyer's Singleton (`static FileLogger instance;` in `getInstance()`). Constructor, copy constructor, assignment operator, and destructor are `private`. Publicly implements `common/ILogger.h` so Dev 3 (`StateManager::setLogger`) and Dev 4 (`SecurityManager`) can accept `&FileLogger::getInstance()` as `ILogger*` without coupling to `FileLogger`.
- **Trade-off:** C++98 does not guarantee thread-safe function-local static initialization, which is acceptable because the application is single-threaded per the team contract.

### 2. Command — Menu Operations (1–10)
- **Where:** `include/dev1/Command.h`, `src/Command.cpp`, `include/dev1/MenuController.h`, `src/MenuController.cpp`
- **Why chosen:** Replaces a monolithic `switch` statement by encapsulating each menu operation as a polymorphic `Command` stored in `std::map<int, Command*>`.
- **Implementation:** `MenuController` is the Invoker, `MSHFacade` is the Receiver. `Command::isExit()` (overridden to `true` in `ShutdownCommand`) avoids hardcoding option `10` in the loop exit check. Each concrete `Command::execute()` logs `"Command executed: " + getName()` through `MSHFacade::logAction()` so even direct unit test invocations are audited, while `MenuController::run()` logs completion and exact invalid input text.
- **Trade-off:** More small classes and manual cleanup (`delete` in `~MenuController()`, non-copyable).

### 3. Facade — `MSHFacade`
- **Where:** `include/dev1/MSHFacade.h`, `src/MSHFacade.cpp`, `include/dev1/ServiceInterfaces.h`
- **Why chosen:** Decouples the menu layer from concrete Dev 2/3/4 implementations (`DeviceManager`, `ModeManager`, `StateManager`, `SecurityManager`).
- **Implementation:** Accepts five narrow, non-owning service interfaces (`IHomeStatusService`, `IDeviceService`, `IModeService`, `IStateService`, `IShutdownService`) plus an optional `ILogger*` (defaulting to `FileLogger::getInstance()` when `NULL`). Missing services print a safe `"not connected"` message so Dev 1 builds and runs independently with mocks.

## Design Decisions & Integration Notes
- **Repository CMake compatibility:** `CMakeLists.txt` uses `CMAKE_CXX_STANDARD 98`, `CMAKE_CXX_EXTENSIONS OFF`, `-Wall -Wextra -pedantic`, and guards `dev1_app` / `dev1_test` with `if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)`. The Integrator can uncomment `add_subdirectory(modules/dev1_menu_log)` in the root `CMakeLists.txt` and link `dev1_menu_log`.
- **Shared headers untouched:** Uses the repository's `include/common/ILogger.h` (`MSH_COMMON_ILOGGER_H`) directly without duplicating or editing shared headers.
- **Cross-module input rule:** Service adapters should read every answer via `std::getline` rather than `in >> x` and consume all inputs belonging to their operation. Blank lines are also skipped in `MenuController::readChoice()` as extra protection.
- **Logger wiring:** Pass `&FileLogger::getInstance()` as `ILogger*` to Dev 3 (`StateManager::setLogger`) and Dev 4 (`SecurityManager`).
- **Keyboard confirmation:** Standard C++98 has no portable single-key unbuffered read, so selections are read line-by-line terminated by Enter.

## Problems Found & Solutions

| Problem | Solution |
|---|---|
| Missing `include/common/` headers prevented standalone build outside the repo. | Referenced repository root `../../include` via `target_include_directories` and `MSH_COMMON_INCLUDE_DIR`. |
| Initial `readChoice()` wrote directly into `choice`, so inputs like `1x` or `5 abc` printed an error yet still executed command `1` or `5`. | Reset `choice = 0`, parse into a local `int value = 0`, validate trailing chars and range `1..10`, and assign `choice = value` only on valid input. |
| EOF exited the loop without invoking `IShutdownService::shutdown()`. | On EOF, log `"Input stream closed"` and route to `ShutdownCommand` (`choice = 10`). |
| Sub-prompts leaving a trailing newline could trigger false `"Invalid input"` messages. | Skip blank/whitespace-only lines in `readChoice()` and document the `std::getline` rule in `ServiceInterfaces.h`. |
| Calling `FileLogger::open()` while a file was already open skipped logging shutdown for the prior file. | Call `close()` first when `m_file.is_open()` is true and track `m_fileName`. |
| Logging only in `MenuController` skipped direct `Command::execute()` calls; direct `FileLogger` calls in `MenuController` hindered mocking. | Route logs through `MSHFacade::logAction()` with optional `ILogger*`, log execution in each `Command::execute()`, and log completion/invalid input in `MenuController`. |
| CMake 4 rejects `VERSION 2.8`; C++98 forbids `nullptr`, `override`, smart pointers, lambdas, range-based `for`, `enum class`, `std::to_string`. | Updated to `VERSION 3.5...3.16`; used `NULL`, explicit iterators, manual `delete` in destructor, and C++98 `<ctime>` formatting. |

## Build & Test
```sh
cmake -S modules/dev1_menu_log -B build_dev1
cmake --build build_dev1
ctest --test-dir build_dev1 --output-on-failure
```

`test_main.cpp` verifies Singleton identity, `ILogger*` polymorphism, append/reopen/close safety, ignored writes when closed, exact call order for commands 1–10, blank-line skipping, trailing-char/non-numeric/out-of-range rejection, menu redisplay count, timestamp format, EOF shutdown via `ShutdownCommand`, `NULL` service handling, and direct `Command::execute()` logging.

## AI Usage Declaration
AI coding assistants (Claude and Antigravity) were used as supporting tools during the development of the Developer 1 module (`modules/dev1_menu_log`):

- **Design & Code Assistance:** Reviewing the initial module structure against the team's shared C++98 contract (`Types.h`, `IDevice.h`, `ILogger.h`) and combining two draft implementations of `FileLogger` (Singleton), `Command`, `MSHFacade` (Facade), and `MenuController`.
- **Debugging & Refactoring:** Fixing the trailing-character input parsing bug in `MenuController::readChoice()` (e.g., rejecting `1x` and `5 abc`), skipping blank lines left by sub-prompts, routing EOF through `ShutdownCommand`, adding optional `ILogger*` injection in `MSHFacade`, and aligning `CMakeLists.txt` for both standalone and `add_subdirectory` builds.
- **Testing & Documentation:** Expanding `test_main.cpp` mock tests, refining `Dev1_Class_Diagram.puml`, drafting the 22 LLRs (`LLR.md`) mapped to `REQ1–REQ4`, and structuring `Report.md`.
- **Human Review & Verification:** I reviewed all generated code against the course requirements and C++98 restrictions (`-std=c++98 -Wall -Wextra -pedantic`), verified all standalone and integration-style builds with `cmake` and `ctest` (all checks passed), supplied the team member information for the `About` screen, and managed the Git branch workflow and final submission.

## Commit History
TODO: insert screenshot of the `dev1-menu-log` branch commit history.
