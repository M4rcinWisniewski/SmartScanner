/*
Creates engine for recursively traversing the file directory
Uses filesystem
*/

#include "ScannerEngine.hpp"
#include <filesystem>

void ScannerEngine::startScan(const std::string &rootPath) {
  setScanning(true);
  for (const auto &entry :
       std::filesystem::recursive_directory_iterator(rootPath)) {
    if (entry.is_regular_file()) {
      for (auto &analyzer : analyzers) {
        analyzer->analyze(entry.path());
      }
      processedFiles++;
    }
  }
  setScanning(false);
}
