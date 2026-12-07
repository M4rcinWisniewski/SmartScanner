# SmartScanner

A terminal-based sensitive data scanner written in modern C++ with a clean TUI built using FTXUI. SmartScanner recursively scans target directories for files to detect exposed credentials and personally identifiable information, providing live scan metrics and report export.

![SmartScanner TUI](assets/tui_preview.png)

## Features

- **Sensitive Data Detection:** Scans files for email addresses, phone numbers, and SSH keys.
- **Interactive TUI:** Keyboard and mouse driven terminal interface with live counters (`FOUND`, `PROCESSED`, `EXECUTION TIME`) and a detailed preview pane for inspecting individual findings.
- **Report Export:** Allows exporting scan results directly from the interface.
- **Fast Execution:** Built with native C++ (`std::filesystem` and regex/string matching) for low-overhead directory traversal.

## Tech Stack & Dependencies

- **Language:** C++17 / C++20
- **UI Library:** [FTXUI](https://github.com/ArthurSonzogni/FTXUI)
- **Build System:** CMake (or `g++` / `clang++`)

## Build & Run

### Using CMake
```bash
git clone [https://github.com/](https://github.com/)<twoj-nick>/SmartScanner.git
cd SmartScanner
cmake -B build
cmake --build build
./build/SmartScanner
