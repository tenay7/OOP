#ifndef LAB3_GAME_HPP
#define LAB3_GAME_HPP

#include <optional>
#include <string>
#include <type_traits>
#include <utility>

#include "GameBase.hpp"
#include "ILevelGenerator.hpp"
#include "ILogger.hpp"

class FileLevelGenerator;

// Шаблонный класс игры (ЛР №3): жизненный цикл партии.
template <typename T>
class Game : public GameBase {
  static_assert(std::is_base_of_v<ILevelGenerator, T>,
                "T must derive from ILevelGenerator");

 public:
  template <typename... Args>
  explicit Game(Args&&... args) : generator_(std::forward<Args>(args)...) {
    generator_.generateLevel(*this, 1);
  }

  void startNewGame() override {
    clearLevel();
    setResult(GameResult::Playing);
    generator_.generateLevel(*this, 1);
    if (logger() != nullptr) {
      logger()->logGameInfo("New game started");
    }
  }

  bool nextLevel() override {
    const auto total = generator_.totalLevels();
    const int next = generator_.currentLevel() + 1;
    if (total.has_value() && next > total.value()) {
      return false;  // все уровни пройдены — победа
    }
    Robot* player = findPlayer();
    if (player == nullptr) {
      return false;
    }
    player->setCurrentEnergy(player->getMaxEnergy());

    if (!difficulty().keepStatusesBetweenLevels) {
      player->clearStatuses();
    }
    
    generator_.generateLevel(*this, next);
    setResult(GameResult::Playing);
    if (logger() != nullptr) {
      logger()->logGameInfo("Advanced to level " + std::to_string(next));
    }
    return true;
  }

  int currentLevel() const override { return generator_.currentLevel(); }

  std::optional<int> totalLevels() const override {
    return generator_.totalLevels();
  }

  void setCurrentLevel(int levelNumber) override {
    generator_.setCurrentLevel(levelNumber);
  }

  bool isFixedFileMode() const override {
    return std::is_same_v<T, FileLevelGenerator>;
  }

 private:
  T generator_;
};

#endif  // LAB3_GAME_HPP