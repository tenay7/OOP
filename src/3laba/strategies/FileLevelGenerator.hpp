#ifndef FILE_LEVEL_GENERATOR_HPP
#define FILE_LEVEL_GENERATOR_HPP

#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "GameBase.hpp"
#include "ILevelGenerator.hpp"

// FileLevelGenerator — читает фиксированные уровни из файла.
// Конструктор сразу парсит и валидирует весь файл: при ошибке бросает
// std::runtime_error с указанием номера строки и причины.
// totalLevels() == количество успешно разобранных блоков [level].
class FileLevelGenerator : public ILevelGenerator {
 public:
  explicit FileLevelGenerator(const std::string& path);

  void generateLevel(GameBase& game, int levelNumber) override;
  std::optional<int> totalLevels() const override;
  int currentLevel() const override;
  void setCurrentLevel(int levelNumber) override;

 private:
  struct EnemyDef {
    std::string name;
    int hp, attack, energy;
    bool isEnemy;
    int x, y;
    std::string abilityName;
  };
  struct FactoryDef { int x, y, period, maxSpawns; };
  struct StatusCellDef { int x, y; std::string statusName; };
  struct LevelDef {
    int width = 0, height = 0;
    std::vector<std::pair<int,int>> impassable;
    std::vector<std::pair<int,int>> swamp;
    std::vector<StatusCellDef> statusCells;
    std::pair<int,int> playerPos{0, 0};
    bool hasPlayer = false;
    std::vector<EnemyDef> enemies;
    std::vector<FactoryDef> factories;
  };

  void parse(const std::string& path);
  [[noreturn]] void fail(int line, const std::string& msg) const;

  std::vector<LevelDef> levels_;
  int currentLevel_ = 0;
  std::string sourcePath_;
};

#endif  // FILE_LEVEL_GENERATOR_HPP