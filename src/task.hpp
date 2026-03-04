#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include <nlohmann/json.hpp>

class Task {
public:
    std::string description;
    bool isDone;
    std::string category;

    // Required by nlohmann/json for loading data
    Task() = default;

    Task(std::string desc, std::string cat = "General") 
        : description(std::move(desc)), isDone(false), category(std::move(cat)) {}

    // The magic macro that enables automatic JSON conversion
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Task, description, isDone, category)
};

#endif
