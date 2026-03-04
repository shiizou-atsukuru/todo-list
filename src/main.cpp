#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <vector>
#include <list>
#include <string>
#include <functional> // <--- Added this to fix the lambda error
#include "task.hpp"
#include "storage.hpp"

using namespace ftxui;
using namespace std;

int main() {
    Storage storage("data/tasks.json");
    auto loadedTasks = storage.loadTasks();
    list<::Task> myTasks(loadedTasks.begin(), loadedTasks.end());

    auto screen = ScreenInteractive::Fullscreen();

    string task_desc = "";
    string task_cat = "";
    
    auto SaveData = [&]() {
        vector<::Task> tasksToSave(myTasks.begin(), myTasks.end());
        storage.saveTasks(tasksToSave);
    };

    Component input_desc = Input(&task_desc, "Type task description here...");
    Component input_cat = Input(&task_cat, "Category (e.g. Work, Home)...");
    auto task_list = Container::Vertical({});

    // 1. Explicitly declare the type of the function FIRST
    std::function<void()> RefreshUI;

    // 2. Then define what it does
    RefreshUI = [&]() {
        task_list->DetachAllChildren(); 
        
        myTasks.sort([](const ::Task& a, const ::Task& b) {
            if (a.category == b.category) return a.description < b.description;
            return a.category < b.category;
        });

        for (auto it = myTasks.begin(); it != myTasks.end(); ++it) {
            string label = "[" + it->category + "] " + it->description;
            
            CheckboxOption opt;
            opt.on_change = [&] { SaveData(); }; 
            auto cb = Checkbox(label, &it->isDone, opt);

            ButtonOption del_opt = ButtonOption::Simple();
            auto del_btn = Button("  X  ", [&, it] {
                myTasks.erase(it); 
                SaveData();        
                RefreshUI(); // <--- Now the compiler knows what this is!
            }, del_opt);

            auto row_container = Container::Horizontal({cb, del_btn});
            
            auto row_renderer = Renderer(row_container, [cb, del_btn] {
                return hbox({
                    cb->Render() | flex,
                    del_btn->Render() | color(Color::Red) | bold
                });
            });

            task_list->Add(row_renderer);
        }
    };

    RefreshUI();

    Component add_btn = Button(" Add Task ", [&] {
        if (!task_desc.empty()) {
            string cat = task_cat.empty() ? "General" : task_cat;
            myTasks.push_back(::Task(task_desc, cat));
            task_desc = ""; 
            task_cat = "";  
            SaveData();     
            RefreshUI();    
        }
    });

    Component quit_btn = Button(" Quit ", [&] {
        screen.Exit();
    });

    auto layout = Container::Vertical({
        task_list,
        Container::Horizontal({ input_desc, input_cat, add_btn }),
        quit_btn
    });

    auto renderer = Renderer(layout, [&] {
        return vbox({
            text(" --- C++23 Task Manager --- ") | bold | color(Color::Cyan) | center,
            separator(),
            task_list->Render() | vscroll_indicator | frame | flex,
            separator(),
            text(" Create New Task:") | bold,
            hbox({
                input_desc->Render() | border | flex,
                input_cat->Render() | border | size(WIDTH, EQUAL, 30),
                add_btn->Render() | border
            }),
            quit_btn->Render() | center
        }) | border | size(WIDTH, GREATER_THAN, 60);
    });

    screen.Loop(renderer);
    return 0;
}