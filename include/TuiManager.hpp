#pragma once
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <thread> 
#include <string>
#include <vector>
#include "ScannerEngine.hpp"
#include "ResultRegistry.hpp"

/**
 * @class TuiManager
 * @brief Handles the Terminal User Interface layout, event loop, and rendering logic.
 *
 * This class serves as the Consumer in the application's Producer-Consumer framework.
 * It periodically pulls data snapshots from the thread-safe ResultRegistry, builds 
 * reactive FTXUI component trees, and manages asynchronous terminal frame refreshes.
 */
class TuiManager {
public:
    /**
     * @brief Constructs the TUI manager, linking it to the core engine and repository.
     * @param engine Reference to the backend ScannerEngine.
     * @param registry Reference to the thread-safe ResultRegistry.
     */
    TuiManager(ScannerEngine& engine, ResultRegistry& registry);

    /**
     * @brief Initializes the terminal wrapper nodes, sets up components, and enters the interactive loop.
    */
    void run();

private:
    ScannerEngine& engine_;                ///< Reference to the scanning core system
    ResultRegistry& registry_;             ///< Reference to the synchronized data buffer
    ftxui::ScreenInteractive screen_;      ///< FTXUI interactive fullscreen rendering context
    std::string path_str = "./";           ///< Bound string containing the directory path input by the user
    std::jthread scan_thread;              ///< Explicit background worker thread managing the engine lifecycle
    int selected_row = 0;                  ///< Index tracking the currently focused row in the findings menu
    int frame_counter = 0;                 ///< Monotonically increasing frame counter used to animate the scanner spinner
    std::vector<std::string> menu_entries; ///< Formatted string collection derived from registry data for display purposes

    /**
     * @brief Legacy or secondary helper layout method to draw raw static tables.
     * @return ftxui::Element An immutable UI document subtree representing the tabular view.
     */
    ftxui::Element renderResultsTable();
};