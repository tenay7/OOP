#include "Cell.hpp"

#include <random>
#include <utility>

Cell::Cell(bool isPassable, int movementCost)
    : isPassable_(isPassable),
      movementCost_(movementCost),
      visited_(false) {
  if (movementCost_ < config::kMinMovementCost) {
    movementCost_ = config::kMinMovementCost;
  }
}

Cell::Cell(const Cell& other)
    : isPassable_(other.isPassable_),
      movementCost_(other.movementCost_),
      visited_(other.visited_) {
  for (const auto& status : other.cellStatuses_) {
    if (status) {
      cellStatuses_.push_back(status->clone());
    }
  }
}

Cell& Cell::operator=(const Cell& other) {
  if (this != &other) {
    isPassable_ = other.isPassable_;
    movementCost_ = other.movementCost_;
    visited_ = other.visited_;

    cellStatuses_.clear();
    for (const auto& status : other.cellStatuses_) {
      if (status) {
        cellStatuses_.push_back(status->clone());
      }
    }
  }
  return *this;
}

Cell::Cell(Cell&& other) noexcept = default;
Cell& Cell::operator=(Cell&& other) noexcept = default;

bool Cell::isPassable() const { return isPassable_; }
void Cell::setPassable(bool isPassable) { isPassable_ = isPassable; }
int Cell::getMovementCost() const { return movementCost_; }

void Cell::setMovementCost(int cost) {
  if (cost >= config::kMinMovementCost) {
    movementCost_ = cost;
  }
}

bool Cell::isVisited() const { return visited_; }
void Cell::setVisited(bool visited) { visited_ = visited; }

void Cell::addStatus(std::unique_ptr<IStatus> status) {
  if (status) {
    cellStatuses_.push_back(std::move(status));
  }
}

std::unique_ptr<IStatus> Cell::popRandomStatus() {
  if (cellStatuses_.empty()) {
    return nullptr;
  }
  static std::mt19937 gen(std::random_device{}());
  std::uniform_int_distribution<> distrib(
      0, static_cast<int>(cellStatuses_.size()) - 1);
  const int idx = distrib(gen);

  auto status = std::move(cellStatuses_[idx]);
  cellStatuses_.erase(cellStatuses_.begin() + idx);
  return status;
}

bool Cell::hasStatuses() const { return !cellStatuses_.empty(); }

const std::vector<std::unique_ptr<IStatus>>& Cell::statuses() const { return cellStatuses_; }
void Cell::clearStatuses() { cellStatuses_.clear(); }