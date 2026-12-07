/**
 * @mainpage SmartScanner - Documentation
 *
 * @section intro_sec Introduction
 * SmartScanner is a modern, high-performance security auditing tool written in C++20. 
 * It scans target directories recursively to detect exposed sensitive data such as SSH public keys, 
 * credit card numbers, and email addresses using advanced regular expressions (<regex>).
 *
 * @section arch_sec Architecture (Producer-Consumer)
 * The application is fully asynchronous and strictly follows the **Producer-Consumer** design pattern:
 * - **Producer:** The `ScannerEngine` runs in a background `std::jthread` utilizing `std::filesystem` 
 * to traverse directories without locking the interface.
 * - **Buffer:** The `ResultRegistry` acts as a thread-safe repository protected by a `std::mutex` 
 * to prevent data races.
 * - **Consumer:** The `TuiManager` leverages the FTXUI library to display findings in a responsive, 
 * color-coded terminal dashboard, using `<ranges>` views to keep the view updated.
 *
 * @section features_sec Key Features
 * - **Non-blocking UI:** Asynchronous multi-threading using modern C++20 `std::jthread`.
 * - **Polymorphic Scanners:** Built upon the Open-Closed Principle (OCP) using an `IFileAnalyzer` interface.
 * - **Modern C++20 Stack:** Utilizes `<ranges>` (views::reverse), `<filesystem>`, and atomic operations.
 * - **Interactive TUI:** Sleek Terminal User Interface with automatic refresh rates and visual feedback.
 */