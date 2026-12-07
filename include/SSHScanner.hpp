#pragma once
#include <filesystem>
#include <fstream>
#include <regex>
#include <string>
#include "IFileAnalyzer.hpp"
#include "ResultRegistry.hpp"

/**
 * @class SSHScanner
 * @brief Scanner module designed to detect exposed SSH public keys.
 *
 * Inherits from IFileAnalyzer. It parses text files line-by-line using a specialized
 * regular expression tailored to detect standard RSA public keys (`ssh-rsa AAAA...`).
 */
class SSHScanner : public IFileAnalyzer {
private:
    ResultRegistry& registry_; ///< Reference to the shared buffer where findings are logged

public:
    /**
     * @brief Constructs the SSH scanner plugin and binds it to the shared registry.
     * @param reg Reference to the system's central ResultRegistry.
     */
    SSHScanner(ResultRegistry& reg) : registry_(reg) {}

    /**
     * @brief Performs a line-by-line regex search within a file to find exposed SSH keys.
     * * Opens the target file safely using an input stream. If an explicit SSH RSA match 
     * is found, it immediately commits a "CRITICAL" Finding to the registry and halts 
     * further parsing of that specific file.
     * * @param path The filesystem path of the file to be audited.
     */
    void analyze(const std::filesystem::path& path) override {
        std::ifstream file(path);
        if (!file.is_open()) return;

        std::string line;
        // Regex targeting standard SSH RSA public keys and capturing the associated comment/email area.
        std::regex ssh_regex(R"(ssh-rsa AAAA[0-9A-Za-z+/]+[=]{0,3} ([^@]+@[^@]+))");

        while (std::getline(file, line)) {
            if (std::regex_search(line, ssh_regex)) {
                registry_.addResult({"SSH Key", path.string(), "CRITICAL"});
                break; 
            }
        }
    }

    /**
     * @brief Returns the technical display name of this module.
     * @return std::string Static identifier "SSH Scanner".
     */
    std::string getScannerName() const override { return "SSH Scanner"; }
};