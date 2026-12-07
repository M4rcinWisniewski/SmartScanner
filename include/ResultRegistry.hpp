#pragma once
#include <vector>
#include <mutex>
#include <string>

/**
 * @struct Finding
 * @brief Structure representing a single detected threat or scanner match.
 */
struct Finding { 
    std::string type;   ///< The type of threat found (e.g., SSH Key, Email, Credit Card)
    std::string path;   ///< The absolute or relative path to the file containing the threat
    std::string status; ///< The severity or verification status of the finding (e.g., CRITICAL, SUSPICIOUS)
};

/**
 * @class ResultRegistry
 * @brief A thread-safe repository and buffer for storing application findings.
 *
 * This class acts as the shared Thread-Safe Buffer in the Producer-Consumer pattern.
 * It synchronizes access between the background scanner threads (Producers) 
 * and the main TUI rendering thread (Consumer).
 */
class ResultRegistry {
private:
    std::vector<Finding> findings; ///< Internal container holding all discovered findings
    std::mutex mtx;                ///< Mutex to guarantee mutual exclusion and avoid data races

public:
    /**
     * @brief Thread-safely appends a new finding to the registry.
     * @param f The Finding object populated by a scanner module.
     */
    void addResult(Finding f) {
        std::lock_guard<std::mutex> lock(mtx);
        findings.push_back(f);
    }

    /**
     * @brief Thread-safely retrieves a snapshot copy of all findings collected so far.
     * @return std::vector<Finding> A copy of the current findings vector.
     */
    std::vector<Finding> getFindings() {
        std::lock_guard<std::mutex> lock(mtx);
        return findings;
    }

    /**
     * @brief Thread-safely clears all stored findings to prepare for a new scan session.
     */
    void clear() {
        std::lock_guard<std::mutex> lock(mtx);
        findings.clear(); 
    }
};