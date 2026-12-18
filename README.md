# CENG-464: My Sweet Home (MSH)

C++98 Design Patterns Term Project (1 Integrator + 4 Developers).

## Klasör Yapısı

```text
ceng464-msh/
├── CMakeLists.txt              # Ana proje build dosyası (Integrator)
├── include/common/             # Ortak sözleşme header'ları (DEĞİŞTİRMEYİN)
│   ├── Types.h
│   ├── IDevice.h
│   └── ILogger.h
├── modules/
│   ├── dev1_menu_log/          # Developer 1 (Menu, Facade, Command, Logger)
│   ├── dev2_devices/           # Developer 2 (Devices, Factories, Prototype, Adapter)
│   ├── dev3_modes_states/      # Developer 3 (Modes, States, Memento)
│   └── dev4_security/          # Developer 4 (Alarm, Observer, Security & Detection)
├── docs/
│   ├── uml/                    # Her developer'ın .puml ve .png dosyaları
│   └── reports/                # Her developer'ın .docx rapor bölümü
└── src/                        # Ana birleştirilmiş main.cpp (Integrator)
```

## Branch'ler

- `main`: Ana entegrasyon dalı (yalnızca Integrator merge eder)
- `dev1-menu-log`: Developer 1
- `dev2-devices`: Developer 2
- `dev3-modes-states`: Developer 3
- `dev4-security`: Developer 4
