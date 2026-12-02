#ifndef RANDOMLEVELGENERATOR_H
#define RANDOMLEVELGENERATOR_H

#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <random>
#include <string>

#include "AbilityFactory.hpp"
#include "GameBase.hpp"
#include "GameConstants.hpp"
#include "ILevelGenerator.hpp"
#include "Robot.hpp"
#include "StatusFactory.hpp"

// Генератор случайных уровней. Сложность растёт с номером уровня:
// больше врагов, выше их ранги, больше клеток со статусами.
// N — количество уровней (0 = бесконечный режим).
template <int N>
class RandomLevelGenerator : public ILevelGenerator {
 public:
  RandomLevelGenerator() : engine_(std::random_device{}()) {}

  void generateLevel(GameBase& game, int levelNumber) override {
    currentLevel_ = levelNumber;

    // Игрок (если есть) остаётся в игре — сохраняем прогресс
    game.clearEnemiesAndFactories();

    const int fieldSize =
        std::min(config::kFieldWidth + levelNumber * 2, config::kMaxFieldSize);
    game.resetField(fieldSize, fieldSize);

    // Заводы ставим до спавна роботов: их клетки непроходимы
    game.factories().emplace_back(1, 1, 5);
    game.factories().back().setEnemyStatPercent(
        game.difficulty().enemyStatPercent);
    for (auto& factory : game.factories()) {
      factory.placeOnField(game.field());
    }

    const int centerX = fieldSize / 2;
    const int centerY = fieldSize / 2;
    Robot* player = game.findPlayer();
    if (player == nullptr) {
      game.addRobot(std::make_unique<Robot>("Player", 100, 15, 50, false,
                                            centerX, centerY));
    } else {
      player->setPosition(centerX, centerY);
    }

    spawnEnemies(game, levelNumber, fieldSize, centerX, centerY);
    addExtraStatusCells(game, levelNumber, fieldSize);
  }

  std::optional<int> totalLevels() const override {
    return N > 0 ? std::optional<int>(N) : std::nullopt;
  }

  int currentLevel() const override { return currentLevel_; }
  void setCurrentLevel(int levelNumber) override {
    currentLevel_ = levelNumber < 1 ? 1 : levelNumber;
  }

 private:
  void spawnEnemies(GameBase& game, int levelNumber, int fieldSize, int centerX,
                    int centerY) {
    const int enemyCount = 1 + levelNumber;
    std::uniform_int_distribution<int> coord(0, fieldSize - 1);

    for (int i = 0; i < enemyCount; ++i) {
      int x = 0;
      int y = 0;
      int attempts = 0;
      do {
        x = coord(engine_);
        y = coord(engine_);
        ++attempts;
      } while (!isFreeForEnemy(game, x, y, centerX, centerY) &&
               attempts < kMaxSpawnAttempts);
      if (attempts >= kMaxSpawnAttempts) {
        continue;  // свободных клеток нет — враг не создаётся
      }

      const int percent = game.difficulty().enemyStatPercent;
      auto enemy =
          std::make_unique<Robot>("Enemy" + std::to_string(i + 1),
                                  (80 + levelNumber * 10) * percent / 100,
                                  (10 + levelNumber * 2) * percent / 100,
                                  35 * percent / 100, true, x, y);
      // Требование 1.b: вражеские ранги сразу высокие
      for (int rank = 1; rank < levelNumber; ++rank) {
        enemy->addXp(enemy->getXpForRank());
      }
      enemy->addAbility(AbilityFactory::createRandomEnemyAbility());
      game.addRobot(std::move(enemy));
    }
  }

  bool isFreeForEnemy(GameBase& game, int x, int y, int centerX,
                      int centerY) const {
    if (std::abs(x - centerX) + std::abs(y - centerY) < kMinSpawnDistance) {
      return false;
    }
    if (!game.field().getCell(x, y).isPassable()) {
      return false;
    }
    return !game.field().isCellOccupied(x, y, game.getRobotPointers());
  }

  void addExtraStatusCells(GameBase& game, int levelNumber, int fieldSize) {
    std::uniform_int_distribution<int> coord(0, fieldSize - 1);
    const int extraCells = levelNumber * 2;
    for (int i = 0; i < extraCells; ++i) {
      Cell& cell = game.field().getCell(coord(engine_), coord(engine_));
      if (cell.isPassable()) {
        cell.addStatus(StatusFactory::createRandom());
      }
    }
  }

  static constexpr int kMinSpawnDistance = 5;
  static constexpr int kMaxSpawnAttempts = 200;

  int currentLevel_ = 0;
  std::mt19937 engine_;
};

#endif  // RANDOMLEVELGENERATOR_H