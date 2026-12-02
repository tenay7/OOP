#include "Menu.hpp"

#include <iostream>

#include "Game.hpp"
#include "GameConstants.hpp"
#include "ILogger.hpp"
#include "RandomLevelGenerator.hpp"

Menu::Menu(InputHandler& input, SaveManager& saves, ILogger* logger)
    : input_(input),
      saves_(saves),
      logger_(logger),
      engine_(std::random_device{}()) {}

void Menu::run() {
  bool running = true;
  while (running) {
    std::cout << "\n=== MAIN MENU ===\n"
              << "1. New game: 5 random levels\n"
              << "2. New game: endless mode\n"
              << "3. Load game\n"
              << "4. Fixed levels from file\n"
              << "5. Exit\n"
              << "Your choice: ";
    const int choice = readChoice(5);
    switch (choice) {
      case 1: {
        emitProgramInfo("Session started: random 5 levels");
        Game<RandomLevelGenerator<5>> game;
        game.setDifficulty(chooseDifficulty());
        runSession(game);
        break;
      }
      case 2: {
        emitProgramInfo("Session started: endless mode");
        Game<RandomLevelGenerator<0>> game;
        game.setDifficulty(chooseDifficulty());
        runSession(game);
        break;
      }
      case 3:
        runLoadSession();
        break;
      case 4:
        runFixedSession();
        break;
      default:
        emitProgramInfo("Program exit from menu");
        running = false;
        break;
    }
  }
}

void Menu::runLoadSession() {
  emitProgramInfo(std::string("Load attempted from ") + config::kSaveFilePath);
  int mode = 5;
  if (!saves_.peekMode(config::kSaveFilePath, mode)) {
    std::cout << "No valid save at " << config::kSaveFilePath << ".\n";
    return;
  }
  if (mode == config::kEndlessModeTag) {
    tryLoadAndRun<Game<RandomLevelGenerator<0>>>();
  } else if (mode == config::kFixedFileModeTag) {
    try {
      Game<FileLevelGenerator> game(std::string("config/levels.txt"));
      if (!saves_.load(game, config::kSaveFilePath)) {
        std::cout << "Load failed: returning to menu.\n";
        return;
      }
      runSession(game);
    } catch (const std::exception& e) {
      std::cout << "Cannot load fixed levels: " << e.what() << "\n";
    }
  } else {
    tryLoadAndRun<Game<RandomLevelGenerator<5>>>();
  }
}

void Menu::runFixedSession() {
  emitProgramInfo("Session started: fixed levels from config/levels.txt");
  try {
    Game<FileLevelGenerator> game(std::string("config/levels.txt"));
    game.setDifficulty(chooseDifficulty());
    runSession(game);
  } catch (const std::exception& e) {
    std::cout << "Cannot load fixed levels: " << e.what() << "\n";
    if (logger_ != nullptr) {
      logger_->logProgramError(std::string("levels.txt error: ") + e.what());
    }
  }
}

int Menu::readChoice(int optionCount) {
  int choice = 0;
  do {
    choice = input_.readNumber();
  } while (choice < 1 || choice > optionCount);
  return choice;
}

void Menu::emitProgramInfo(const std::string& message) const {
  if (logger_ != nullptr) {
    logger_->logProgramInfo(message);
  }
}

DifficultySettings Menu::chooseDifficulty() {
  std::cout << "Difficulty: 1=Easy 2=Normal 3=Hard\nYour choice: ";
  int c = 0;
  do {
    c = input_.readNumber();
  } while (c < 1 || c > 3);
  DifficultySettings d;
  d.applyLevel(static_cast<Difficulty>(c - 1));
  d.rollModifiers(engine_);
  printModifiers(d);
  return d;
}

void Menu::printModifiers(const DifficultySettings& d) const {
  std::cout << "Enemy strength: " << d.enemyStatPercent << "%\n";
  if (d.oneAbilityPerTurn) std::cout << "Modifier: 1 ability per turn\n";
  if (d.randomStatusEachTurn)
    std::cout << "Modifier: random status each turn\n";
  if (d.keepStatusesBetweenLevels)
    std::cout << "Modifier: statuses persist between levels\n";
  if (d.noAbilityUpgrades) std::cout << "Modifier: no ability upgrades\n";
}