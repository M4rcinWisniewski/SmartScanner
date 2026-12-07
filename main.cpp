/* 
Executes the program
Creates scanners and runs the TUI
*/

#include "ScannerEngine.hpp"
#include "ResultRegistry.hpp"
#include "TuiManager.hpp"
#include "EmailScanner.hpp"
#include "CreditCardScanner.hpp"
#include "SSHScanner.hpp"


int main() {
    ResultRegistry registry;
    ScannerEngine engine(registry);

    engine.addAnalyzer(std::make_unique<EmailScanner>(registry));
    engine.addAnalyzer(std::make_unique<CreditCardScanner>(registry));
    engine.addAnalyzer(std::make_unique<SSHScanner>(registry));
    
    TuiManager tui(engine, registry);
    tui.run();

    return 0;
}