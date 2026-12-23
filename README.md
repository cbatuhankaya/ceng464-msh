# CENG-464: My Sweet Home (MSH)

ISO C++98 Design Patterns Term Project (`-std=c++98 -Wall -Wextra -pedantic`, 0 warnings).

## Team & Roles

| Role | Member | Student ID | Branch | Responsibility |
| :--- | :--- | :--- | :--- | :--- |
| **Integrator** | Ahmet Bal | 230201031 | `main` | Integration, Top-Level CMake, Demo & Presentation |
| **Developer 1** | Tuğba Metin | 230201020 | `dev1-menu-log` | Menu, Command, Facade, Singleton `FileLogger` (REQ1–REQ4) |
| **Developer 2** | Ufuk Memiş | 230201053 | `dev2-devices` | Devices, Factory Method, Abstract Factory, Prototype, Adapter (REQ5, 6, 8, 10) |
| **Developer 3** | Leonard Atalay Demir | 230201043 | `dev3-modes-states` | Modes (Strategy), States (State) & History (Memento) (REQ7, 11, 12) |
| **Developer 4** | Cemal Batuhan Kaya | 230201023 | `dev4-security` | `Alarm` (Singleton), Failure Notification (Observer+Strategy), Security/Detection CoR (REQ9, 13–16) |

## Repository Structure (`main`)

```text
ceng464-msh/
├── CMakeLists.txt                     # Top-level C++98 build linking all 4 modules
├── include/common/                    # Shared contract (Types.h, IDevice.h, ILogger.h)
├── src/main.cpp                       # Integrated application (MSHSystemAdapter + 31-step demo)
├── modules/
│   ├── dev1_menu_log/                 # Dev 1 source code, standalone CMakeLists.txt & tests
│   ├── dev2_devices/                  # Dev 2 source code, standalone CMakeLists.txt & tests
│   ├── dev3_modes_states/             # Dev 3 source code, standalone CMakeLists.txt & tests
│   └── dev4_security/                 # Dev 4 source code, standalone CMakeLists.txt & tests
└── docs/
    ├── uml/                           # PlantUML (.puml) & rendered PNG class diagrams for all 4 modules
    ├── reports/                       # Individual developer reports, LLRs & screenshots
    └── deliverables/                  # Final Report PDF & Presentation (PDF / PPTX)
```

## Build & Run

```bash
# Build integrated project (ISO C++98)
cmake -S . -B build && cmake --build build

# Run automated 31-step scenario demo (fast mode)
./build/msh_app --scenario

# Run 31-step scenario demo in real-time (keyboard interrupt supported on Step 25)
./build/msh_app --demo-realtime

# Run interactive MSH menu (1-10)
./build/msh_app
```
