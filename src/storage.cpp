#include "storage.hpp"
#include <fstream>
#include <print>

using json = nlohmann::json;

Storage::Storage(std::string path) : filePath(std::move(path)) {}

void Storage::saveTasks(const std::vector<Task>& tasks) {
    // 1. Convert the entire C++ vector to a JSON object instantly
    json j = tasks; 
    
    // 2. Open the file and write the JSON with a 4-space indent
    std::ofstream file(filePath);
    if (file.is_open()) {
        file << j.dump(4);
    } else {
        std::println(stderr, "Error: Could not open {} for writing.", filePath);
    }
}

std::vector<Task> Storage::loadTasks() {
    std::vector<Task> tasks;
    std::ifstream file(filePath);
    
    // If the file exists and is open, try to read it
    if (file.is_open()) {
        try {
            json j;
            file >> j; // Stream file contents into the JSON object
            tasks = j.get<std::vector<Task>>(); // Convert JSON back to C++ Vector
        } catch (const json::exception& e) {
            std::println(stderr, "Error parsing JSON: {}", e.what());
        }
    }
    return tasks;
}
