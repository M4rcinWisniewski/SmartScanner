#pragma once
#include <filesystem>
#include <fstream>
#include <regex>
#include <string>
#include "IFileAnalyzer.hpp"
#include "ResultRegistry.hpp"

/**
 * @class CreditCardScanner
 * @brief Scanner module focused on identifying exposed payment card numbers.
 *
 * Inherits from IFileAnalyzer. It processes files line-by-line using a regular 
 * expression configured to detect numeric sequences matching common credit card structures 
 * (lengths between 13 and 16 digits, with optional spaces or hyphens).
 */
class CreditCardScanner : public IFileAnalyzer {
private:
    ResultRegistry& registry_; ///< Reference to the shared buffer where logs are written

public:
    /**
     * @brief Constructs the Credit Card scanner module and binds it to the shared registry.
     * @param reg Reference to the system's central ResultRegistry.
     */
    CreditCardScanner(ResultRegistry& reg) : registry_(reg) {}

    /**
     * @brief Inspects a file line-by-line using regex to detect credit card patterns.
     * * Opens the target file stream. If a match corresponding to a credit card format 
     * is detected, it logs a "CRITICAL" Finding to the registry and immediately stops 
     * parsing the remaining lines of that file to save processing cycles.
     * * @param path The filesystem path of the file to be audited.
     */
    void analyze(const std::filesystem::path& path) override {
        std::ifstream file(path);
        if (!file.is_open()) return;

        std::string line;
        // Regex checking word boundaries for 13 to 16 digits, allowing optional spaces/dashes between them.
        std::regex cc_regex(R"(\b(?:\d[ -]*?){13,16}\b)");

        while (std::getline(file, line)) {
            if (std::regex_search(line, cc_regex)) {
                registry_.addResult({"Credit Card", path.string(), "CRITICAL"});
                break; 
            }
        }
    }

    /**
     * @brief Returns the technical display name of this module.
     * @return std::string Static identifier "CC Scanner".
     */
    std::string getScannerName() const override { return "CC Scanner"; }
};