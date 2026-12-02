#ifndef ROBOTFACTORY_H
#define ROBOTFACTORY_H

#include <memory>
#include <vector>

#include "GameConstants.hpp"
#include "GameField.hpp"
#include "Robot.hpp"

// RobotFactory — завод врагов: занимает 2x2 клетки и периодически
// создаёт новых врагов на свободных соседних клетках.
class RobotFactory {
 public:
  RobotFactory(int x, int y, int spawnPeriod,
               int maxSpawns = config::kDefaultMaxSpawns);

  void placeOnField(GameField& field);
  std::unique_ptr<Robot> update(GameField& field,
                                const std::vector<Robot*>& robots);

  int getX() const;
  int getY() const;
  bool coversCell(int x, int y) const;

  // Завод выпустил всех врагов (ЛР №3: условие завершения уровня)
  bool isExhausted() const;
  int getSpawnPeriod() const;
  int getMaxSpawns() const;
  int getTurnsLeft() const;
  int getSpawnedCount() const;
  void setTurnsLeft(int turnsLeft);
  void setSpawnedCount(int spawnedCount);
  void setEnemyStatPercent(int percent);

 private:
  std::unique_ptr<Robot> trySpawnEnemy(GameField& field,
                                       const std::vector<Robot*>& robots);
  bool isFreeCell(int x, int y, const GameField& field,
                  const std::vector<Robot*>& robots) const;

  int x_;
  int y_;
  int spawnPeriod_;
  int maxSpawns_;
  int turnsLeft_;
  int spawnedCount_;
  int enemyStatPercent_ = 100;
};

#endif  // ROBOTFACTORY_H