# 📝 Interactive Task Manager

A fast, modern, and completely containerized console-based Task Manager. Built with C++23, this application features a rich Terminal User Interface (TUI) and relies on Docker to completely eliminate the need for local compiler setups.

## ✨ Features

* **Rich Terminal UI:** A fully interactive interface powered by [FTXUI](https://github.com/ArthurSonzogni/ftxui). Navigate with arrow keys, toggle checkboxes, and type inputs directly in the terminal.
* **Auto-Saving Persistence:** Tasks are instantly serialized and saved to a local `tasks.json` file the moment you make a change, ensuring zero data loss.
* **Smart Categorization:** Tasks are automatically grouped and sorted by their assigned categories in real-time.
* **100% Dockerized:** The C++ compilation and runtime environment are handled entirely by Docker and CMake. No local C++ environment required.

## 🚀 Setup & Run

1. **Build the container:** Open your terminal in the project folder and run:
   ```bash
   docker-compose build
   ```

2. **Run the application:** Double-click the **`run.bat`** file to launch the Task Manager in its own dedicated window!

---

## ⌨️ Controls & Navigation

* **Navigate:** Use the `Up / Down Arrow Keys` or `Tab` to move between your tasks and input fields.
* **Mark as Done:** Highlight a task's checkbox and press `Spacebar`.
* **Delete Task:** Highlight the red `[X]` button next to a task and press `Enter`.
* **Add a New Task:** Navigate to the bottom text fields, type your task and category, highlight `[ Add Task ]`, and press `Enter`.
* **Exit:** Highlight `[ Quit ]` and press `Enter`.

