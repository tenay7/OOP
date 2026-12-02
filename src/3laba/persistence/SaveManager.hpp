#ifndef SAVE_MANAGER_HPP
#define SAVE_MANAGER_HPP

#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include "GameBase.hpp"
#include "GameDifficulty.hpp"

class ILogger;
enum class LogLevel;
// SaveManager — система сохранения/загрузки (ЛР №3, п.3).
// НЕ встроена в класс игры: работает с GameBase через публичный API.
// load() построен по схеме «разбор -> валидация -> применение»:
// при любой ошибке состояние игры остаётся нетронутым (требование отката).
class SaveManager {
 public:
  bool save(const GameBase& game, const std::string& path) const;
  bool load(GameBase& game, const std::string& path) const;
  bool peekMode(const std::string& path, int& mode) const;
  void setLogger(ILogger* logger);

 private:
  // Промежуточные структуры: сначала читаем всё сюда, применяем только
  // после успешной валидации.
  struct StatusData {
    int type = -1;
    int value = 0;
  };
  struct AbilityData {
    int type = -1;
    int param = 0;
  };
  struct CellData {
    int x = 0;
    int y = 0;
    bool passable = true;
    int cost = 1;
    bool visited = false;
    std::vector<StatusData> statuses;
  };
  struct RobotData {
    std::string name;
    bool isEnemy = false;
    int health = 0;
    int maxHealth = 0;
    int attack = 0;
    int energy = 0;
    int maxEnergy = 0;
    int xp = 0;
    int xpForRank = 0;
    int rank = 0;
    int x = 0;
    int y = 0;
    int speed = 0;
    int visibility = 0;
    int pending = 0;
    std::vector<AbilityData> abilities;
    std::vector<StatusData> statuses;
  };
  struct FactoryData {
    int x = 0;
    int y = 0;
    int period = 0;
    int maxSpawns = 0;
    int turnsLeft = 0;
    int spawned = 0;
  };
  struct SaveData {
    int version = 0;
    int level = 0;
    int result = 0;
    int width = 0;
    int height = 0;
    int mode = 5;
    bool hasLevel = false;
    bool hasResult = false;
    bool hasField = false;
    std::vector<CellData> cells;
    std::vector<RobotData> robots;
    std::vector<FactoryData> factories;
    DifficultySettings difficulty;
    bool hasDifficulty = false;
  };

  static constexpr int kSaveVersion = 1;

  // Запись
  void writeCell(std::ostream& out, const Cell& cell, int x, int y) const;
  void writeRobot(std::ostream& out, const Robot& robot) const;
  void writeFactory(std::ostream& out, const RobotFactory& factory) const;

  // Чтение
  bool readSave(const std::string& path, SaveData& data) const;
  bool parseCell(std::istringstream& stream, SaveData& data) const;
  bool parseRobot(std::istringstream& stream, SaveData& data) const;
  bool parseFactory(std::istringstream& stream, SaveData& data) const;

  // Проверка инвариантов перед применением
  bool validate(const SaveData& data) const;

  // Перенос проверенных данных в игру
  void apply(GameBase& game, const SaveData& data) const;
  void emitProgram(LogLevel level, const std::string& message) const;
  ILogger* logger_ = nullptr;
};

#endif  // SAVE_MANAGER_HPP