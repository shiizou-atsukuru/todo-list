#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <vector>
#include <string>
#include "task.hpp"

class Storage {
private:
    std::string filePath;

public:
    Storage(std::string path);
    void saveTasks(const std::vector<Task>& tasks);
    std::vector<Task> loadTasks();
};

#endif
