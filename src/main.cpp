#include <exception>
#include <iostream>

#include "GameLogger.hpp"
#include "InputHandler.hpp"
#include "LogConfig.hpp"
#include "Menu.hpp"
#include "SaveManager.hpp"

int main() {
  try {
    LogConfig logConfig;
    const LogSettings settings = logConfig.load("config/logging.cfg");
    GameLogger<config::kSplitLogFiles> logger(settings);

    InputHandler input("config/controls.cfg");
    SaveManager saves;
    saves.setLogger(&logger);  // сейвы логируются до создания любой игры

    Menu menu(input, saves, &logger);
    menu.run();
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "Critical Error: " << e.what() << "\n";
    return 1;
  }
}