#ifndef GAME_BASE_HPP
#define GAME_BASE_HPP

#include <memory>
#include <optional>
#include <vector>

#include "GameConstants.hpp"
#include "GameDifficulty.hpp"
#include "GameField.hpp"
#include "Robot.hpp"
#include "RobotFactory.hpp"

class ILogger;

// GameBase — состояние партии: поле, роботы, заводы, результат.
// Не знает о генераторе уровней, вводе и выводе (DIP).
// Абстрактный: жизненный цикл уровней реализует Game<T>.
class GameBase {
 public:
  enum class GameResult { Playing, Won, Lost, Aborted, NextLevel, ToMenu };

  GameBase();
  virtual ~GameBase() = default;

  GameBase(const GameBase&) = delete;
  GameBase& operator=(const GameBase&) = delete;

  // Жизненный цикл (реализует шаблонный наследник)
  virtual void startNewGame() = 0;
  virtual bool nextLevel() = 0;
  virtual int currentLevel() const = 0;
  virtual std::optional<int> totalLevels() const = 0;
  virtual void setCurrentLevel(int levelNumber) = 0;

  GameField& field();
  const GameField& field() const;
  // Публичный: генератор — не наследник, а внешний потребитель состояния.
  // Инвариант размера защищает конструктор GameField.
  void resetField(int width, int height);

  void addRobot(std::unique_ptr<Robot> robot);
  std::vector<Robot*> getRobotPointers() const;
  const std::vector<std::unique_ptr<Robot>>& robots() const;
  Robot* findPlayer();

  // Убирает врагов и заводы, игрок остаётся (для генерации следующего уровня)
  void clearEnemiesAndFactories();
  // Полная очистка (новая партия, загрузка сохранения)
  void clearLevel();

  std::vector<RobotFactory>& factories();
  const std::vector<RobotFactory>& factories() const;

  GameResult result() const;
  void setResult(GameResult result);
  virtual bool isFixedFileMode() const { return false; }
  void setLogger(ILogger* logger);
  ILogger* logger() const;
  const DifficultySettings& difficulty() const;
  void setDifficulty(const DifficultySettings& settings);

 private:
  GameField field_;
  std::vector<std::unique_ptr<Robot>> robots_;
  std::vector<RobotFactory> factories_;
  GameResult result_;
  ILogger* logger_ = nullptr;
  DifficultySettings difficulty_;
};

#endif  // GAME_BASE_HPP