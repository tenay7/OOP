#ifndef CELL_H
#define CELL_H

#include <memory>
#include <vector>

#include "GameConstants.hpp"
#include "IStatus.hpp"

// Cell — одна клетка игрового поля.
// Хранит проходимость, стоимость перемещения, флаг посещения (туман войны)
// и шаблоны статусов-ловушек.
class Cell {
 public:
  Cell(bool isPassable, int movementCost = config::kDefaultMovementCost);

  // Правило пяти: глубокое копирование статусов через clone()
  Cell(const Cell& other);
  Cell& operator=(const Cell& other);
  Cell(Cell&& other) noexcept;
  Cell& operator=(Cell&& other) noexcept;
  ~Cell() = default;

  bool isPassable() const;
  void setPassable(bool isPassable);
  int getMovementCost() const;
  void setMovementCost(int cost);

  bool isVisited() const;
  void setVisited(bool visited);

  void addStatus(std::unique_ptr<IStatus> status);
  std::unique_ptr<IStatus> popRandomStatus();
  bool hasStatuses() const;
  const std::vector<std::unique_ptr<IStatus>>& statuses() const;
  void clearStatuses();

 private:
  bool isPassable_;
  int movementCost_;
  bool visited_;
  std::vector<std::unique_ptr<IStatus>> cellStatuses_;
};

#endif  // CELL_H