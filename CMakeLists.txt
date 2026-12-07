cmake_minimum_required(VERSION 3.16) # Recommended for C++20 features
project(SmartScanner)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Fetch FTXUI 
include(FetchContent)
FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
  GIT_TAG v6.1.9
)
FetchContent_MakeAvailable(ftxui)
add_executable(SmartScanner 
    main.cpp 
    src/ScannerEngine.cpp
    src/TuiManager.cpp
)

target_include_directories(SmartScanner PRIVATE include)
target_link_libraries(SmartScanner
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
  PRIVATE pthread 
)