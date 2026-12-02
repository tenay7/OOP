#ifndef GAMEFIELD_H
#define GAMEFIELD_H

#include <vector>

#include "Cell.hpp"
#include "GameConstants.hpp"
#include "Robot.hpp"

class ILogger;

// GameField — владелец сетки клеток. Отвечает за геометрию,
// проходимость, перемещение роботов и память тумана войны.
class GameField {
 public:
  enum class MoveResult { Moved = 1, Interaction = 0, Failed = -1 };

  GameField(int width, int height);

  int getWidth() const;
  int getHeight() const;
  bool isWithinField(int x, int y) const;
  Cell& getCell(int x, int y);
  const Cell& getCell(int x, int y) const;

  MoveResult tryMoveRobot(Robot& robot, int newX, int newY,
                          const std::vector<Robot*>& allRobots);

  bool applyCellStatus(Robot& robot, int x, int y);
  void updateVisibility(const Robot& player);
  bool isDiscovered(int x, int y) const;
  bool isVisibleNow(const Robot& player, int x, int y) const;
  bool isCellOccupied(int x, int y, const std::vector<Robot*>& robots,
                      const Robot* except = nullptr) const;
  void setLogger(ILogger* logger);

 private:
  int width_;
  int height_;
  std::vector<std::vector<Cell>> grid_;

  void emitGameError(const std::string& message) const;
  ILogger* logger_ = nullptr;
};

#endif  // GAMEFIELD_H