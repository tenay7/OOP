#ifndef MENU_HPP
#define MENU_HPP

#include <random>
#include <string>

#include "Controller.hpp"
#include "FileLevelGenerator.hpp"
#include "GameDifficulty.hpp"
#include "InputHandler.hpp"
#include "SaveManager.hpp"

class ILogger;

// Menu — главное меню (ЛР3 п.1): новая игра, загрузка, выход.
// Владеет жизненным циклом сессий: создаёт конкретный Game<T>,
// внедряет логгер и передаёт игру контроллеру; правил игры не знает.
class Menu {
 public:
  Menu(InputHandler& input, SaveManager& saves, ILogger* logger);

  void run();

 private:
  template <typename TGame>
  void runSession(TGame& game) {
    game.setLogger(logger_);
    GameController controller(game, input_);
    controller.run();
    if (game.result() == GameBase::GameResult::ToMenu) {
      emitProgramInfo("Returned to main menu");
    }
  }

  template <typename TGame>
  void tryLoadAndRun() {
    TGame game;
    if (!saves_.load(game, config::kSaveFilePath)) {
      std::cout << "Load failed: returning to menu.\n";
      return;
    }
    runSession(game);
  }

  void runLoadSession();
  void runFixedSession();
  int readChoice(int optionCount);
  void emitProgramInfo(const std::string& message) const;

  InputHandler& input_;
  SaveManager& saves_;
  ILogger* logger_;

  DifficultySettings chooseDifficulty();
  void printModifiers(const DifficultySettings& d) const;
  std::mt19937 engine_;
};

#endif  // MENU_HPP