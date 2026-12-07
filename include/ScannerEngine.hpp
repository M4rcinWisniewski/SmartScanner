#pragma once
#include <vector>
#include <memory>
#include <atomic>
#include "IFileAnalyzer.hpp"
#include "ResultRegistry.hpp"

/**
 * @class ScannerEngine
 * @brief Core engine managing the file system traversal and analyzer orchestration.
 *
 * This class acts as the Producer in the Producer-Consumer architecture. It runs 
 * recursively through the directory structure and dispatches files to all registered 
 * polymorphic sub-scanners.
 */
class ScannerEngine {
private:
    ResultRegistry& registry_;                               ///< Reference to the shared thread-safe result repository
    std::vector<std::unique_ptr<IFileAnalyzer>> analyzers;   ///< Collection of registered scanners
    std::atomic<int> processedFiles{0};                      ///< Thread-safe atomic counter tracking analyzed files
    std::atomic<bool> scanning_{false};                      ///< Thread-safe atomic flag indicating if a scan operation is active

public:
    /**
     * @brief Constructs the scanner engine and binds it to a shared registry.
     * @param reg Reference to the shared ResultRegistry instance.
     */
    ScannerEngine(ResultRegistry& reg) : registry_(reg) {}

    /**
     * @brief Registers a new polymorphic scanner module into the engine.
     * @param analyzer A unique pointer to a class implementing IFileAnalyzer.
     */
    void addAnalyzer(std::unique_ptr<IFileAnalyzer> analyzer) {
        analyzers.push_back(std::move(analyzer));
    }

    /**
     * @brief Starts recursively traversing the filesystem from the given root directory.
     * @param rootPath The entry point directory path for the scanner.
     */
    void startScan(const std::string& rootPath);
    
    /**
     * @brief Retrieves the total number of files processed during the current session.
     * @return int The atomic count of scanned files.
     */
    int getProcessedFiles() const { return processedFiles.load(); }

    /**
     * @brief Temporary or mock function returning the estimated total file count.
     * @return int Fixed baseline or maximum file indicator.
     */
    int getTotalFiles() const { return 100; }

    /**
     * @brief Checks the current atomic execution status of the engine.
     * @return true if background scanning is currently active, false otherwise.
     */
    bool isScanning() const { return scanning_.load(); }

    /**
     * @brief Safely toggles or updates the atomic engine scanning status flag.
     * @param state The boolean active status to be stored.
     */
    void setScanning(bool state) { scanning_.store(state); }
};