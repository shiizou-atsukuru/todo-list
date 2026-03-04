cmake_minimum_required(VERSION 3.14)
project(TaskManager CXX)

# Force C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# 1. Automatically download FTXUI from GitHub
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

# 2. Find our JSON library (installed via Docker)
find_package(nlohmann_json REQUIRED)

# 3. Find all our source files
file(GLOB SOURCES "src/*.cpp")
add_executable(taskmanager ${SOURCES})

# 4. Link everything together
target_link_libraries(taskmanager PRIVATE 
    nlohmann_json::nlohmann_json 
    ftxui::component
    ftxui::dom
    ftxui::screen
)