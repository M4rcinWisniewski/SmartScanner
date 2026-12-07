#pragma once
#include <filesystem>
#include <string>

/**
 * @class IFileAnalyzer
 * @brief Base interface for all file scanning modules.
 *
 * A pure virtual class that defines the polymorphic interface for all
 * text-analyzing scanners in the system (SSH, Email, Credit Card).
 * This forms the core of the Strategy/Plugin pattern used in the engine.
 */
class IFileAnalyzer {
public:
    /**
     * @brief Virtual destructor to ensure correct cleanup of derived scanner classes.
     */
    virtual ~IFileAnalyzer() = default;

    /**
     * @brief Analyzes the contents of the specified file for specific threat patterns.
     * @param filePath The filesystem path to the file that needs to be scanned.
     */
    virtual void analyze(const std::filesystem::path& filePath) = 0;

    /**
     * @brief Retrieves the human-readable name of the specific scanner module.
     * @return std::string The name of the scanner (e.g., "SSH Key Scanner").
     */
    virtual std::string getScannerName() const = 0;
};