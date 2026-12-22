# Developer 1 Low-Level Requirements (LLR)

| LLR | Low-level requirement | HLR |
|---|---|---|
| LLR-D1-01 | `MenuController` shall display the MSH main menu with ten numbered options (1–10) including submenu letters matching the project specification. | REQ1 |
| LLR-D1-02 | Option 1 shall map to `GetHomeStatusCommand` and invoke `MSHFacade::getHomeStatus()`. | REQ1 |
| LLR-D1-03 | Options 2 and 3 shall map to `AddDeviceCommand` and `RemoveDeviceCommand`. | REQ1 |
| LLR-D1-04 | Options 4 and 5 shall map to `PowerOnCommand` and `PowerOffCommand`. | REQ1 |
| LLR-D1-05 | Options 6 and 7 shall map to `ChangeModeCommand` and `ChangeStateCommand`. | REQ1 |
| LLR-D1-06 | Options 8, 9, and 10 shall map to `ManualCommand`, `AboutCommand`, and `ShutdownCommand`. | REQ1 |
| LLR-D1-07 | Menu selections shall be read line-by-line from `std::istream` using `std::getline`. | REQ3 |
| LLR-D1-08 | Blank or whitespace-only input lines (e.g., leftovers from sub-prompts) shall be skipped without printing an error. | REQ3 |
| LLR-D1-09 | Non-numeric, trailing-character (e.g., `1x`, `5 abc`), and out-of-range (< 1 or > 10) inputs shall be rejected without executing any command or terminating the menu loop. | REQ3 |
| LLR-D1-10 | End of input (EOF) shall log the closure and execute `ShutdownCommand` so the shutdown service and logger close cleanly. | REQ1, REQ3 |
| LLR-D1-11 | After every completed command except the exit command (`Command::isExit() == true`), the main menu shall be displayed again. | REQ1, REQ3 |
| LLR-D1-12 | The Manual command (8) shall describe all ten options, submenu letters, critical-device protection, and invalid input handling. | REQ2 |
| LLR-D1-13 | The About command (9) shall display product metadata, course context, and the developer role list. | REQ1 |
| LLR-D1-14 | `FileLogger` shall implement `common/ILogger.h` as a non-copyable Singleton accessed via `FileLogger::getInstance()`. | REQ4 |
| LLR-D1-15 | `FileLogger::open()` shall create or open the persistent log file in append mode (`std::ios::app`) at startup, preserving previous records and recording a startup entry. | REQ4 |
| LLR-D1-16 | Calling `FileLogger::open()` while another file is open shall close the prior session cleanly with a shutdown entry before opening the new file. | REQ4 |
| LLR-D1-17 | Every record written by `FileLogger::log()` shall begin with a `[YYYY-MM-DD HH:MM:SS]` timestamp and flush immediately; writes while closed shall be ignored. | REQ4 |
| LLR-D1-18 | `FileLogger::close()` shall record a shutdown entry and close the file stream during shutdown (and as a safety net in the destructor). | REQ4 |
| LLR-D1-19 | Each concrete `Command::execute()` shall log its execution via `MSHFacade::logAction()`, and `MenuController::run()` shall log command completion and exact rejected input text. | REQ1, REQ3, REQ4 |
| LLR-D1-20 | `MenuController` shall own the ten `Command` instances and delete them in its destructor to prevent memory leaks under C++98. | REQ1, REQ3 |
| LLR-D1-21 | `MSHFacade` shall accept non-owning service interfaces and an optional `ILogger*` via constructor or setters, handling `NULL` services safely for mock testing. | REQ1, REQ4 |
| LLR-D1-22 | The module shall compile cleanly with `-std=c++98 -Wall -Wextra -pedantic` without modern C++ features. | REQ1–REQ4 |
