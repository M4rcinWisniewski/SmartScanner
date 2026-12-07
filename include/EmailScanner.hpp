#pragma once
#include "IFileAnalyzer.hpp"
#include "ResultRegistry.hpp" 
#include <regex>
#include <fstream>
#include <iostream>
#include <filesystem>

/**
 * @class EmailScanner
 * @brief Scanner module designed to locate exposed email addresses.
 *
 * Inherits from IFileAnalyzer. It parses text files line-by-line using a comprehensive
 * regular expression to capture email address structures. Unlike high-severity credentials,
 * email leaks are flagged with lower severity.
 */
class EmailScanner : public IFileAnalyzer {
private:
    ResultRegistry& registry_; ///< Reference to the shared buffer where logs are written

public:
    /**
     * @brief Constructs the Email scanner module and binds it to the shared registry.
     * @param reg Reference to the system's central ResultRegistry.
     */
    EmailScanner(ResultRegistry& reg) : registry_(reg) {}

    /**
     * @brief Audits a file line-by-line to detect email address patterns using regex.
     * * Opens the target file stream safely. It evaluates every line against the email regex. 
     * When a match is found, it logs a "WARNING" Finding to the central registry. This scanner
     * processes the entire file to ensure multiple potential leaks are logged.
     * * @param filePath The filesystem path of the file to be audited.
     */
    void analyze(const std::filesystem::path& filePath) override {
        std::ifstream file(filePath);
        if (!file.is_open()) return;

        std::string line;
        // Standard regular expression matching typical user@domain.com patterns
        std::regex emailRegex(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");

        while (std::getline(file, line)) {
            if (std::regex_search(line, emailRegex)) {
                registry_.addResult({"Email", filePath.string(), "WARNING"});
            }
        }
    }

    /**
     * @brief Returns the technical display name of this module.
     * @return std::string Static identifier "Email Scanner".
     */
    std::string getScannerName() const override { return "Email Scanner"; }
};