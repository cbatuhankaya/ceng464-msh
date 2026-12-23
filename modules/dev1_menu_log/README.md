# Dev1: Menu & Log (REQ1–REQ4)

Standalone Developer 1 module for **My Sweet Home (MSH)** inside `modules/dev1_menu_log`.

## Build & Test
```sh
cmake -S modules/dev1_menu_log -B build_dev1
cmake --build build_dev1
ctest --test-dir build_dev1 --output-on-failure
./build_dev1/dev1_app   # creates/appends msh.log in the current directory
```

Flags enforce strict C++98: `-std=c++98 -Wall -Wextra -pedantic`.

## Integration (for Integrator)
1. Uncomment `add_subdirectory(modules/dev1_menu_log)` in the root `CMakeLists.txt` and link `dev1_menu_log`.
2. Implement adapters for the interfaces in `include/dev1/ServiceInterfaces.h` around Dev 2 (`DeviceManager`), Dev 3 (`ModeManager`, `StateManager`), and Dev 4 (`SecurityManager`).
3. Pass `&FileLogger::getInstance()` as `ILogger*` to modules supporting logger injection (`StateManager::setLogger`, `SecurityManager`).
4. Read the `std::getline` input rule in `include/dev1/ServiceInterfaces.h`. `MSHFacade` does not take ownership of injected services or `ILogger*`.

## Artifacts
- `include/dev1/*.h`, `src/*.cpp` — Singleton `FileLogger`, Command hierarchy, `MSHFacade`, `MenuController`
- `test_main.cpp` — Standalone unit/integration mock test suite
- `docs/Dev1_Class_Diagram.puml` (also copied to `docs/uml/dev1_menu_log.puml`)
- `docs/LLR.md` — 22 low-level requirements mapped to REQ1–REQ4
- `docs/Report.md` — Design patterns, decisions, issues/solutions, AI usage & commit history template
