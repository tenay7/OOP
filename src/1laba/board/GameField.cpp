#include "GameField.hpp"

#include <cmath>
#include <random>
#include <stdexcept>

#include "ILogger.hpp"
#include "StatusFactory.hpp"

GameField::GameField(int width, int height) : width_(width), height_(height) {
  if (width_ < config::kMinFieldSize || width_ > config::kMaxFieldSize) {
    throw std::invalid_argument(
        "Width must be between " + std::to_string(config::kMinFieldSize) +
        " and " + std::to_string(config::kMaxFieldSize));
  }
  if (height_ < config::kMinFieldSize || height_ > config::kMaxFieldSize) {
    throw std::invalid_argument(
        "Height must be between " + std::to_string(config::kMinFieldSize) +
        " and " + std::to_string(config::kMaxFieldSize));
  }

  grid_.assign(height_, std::vector<Cell>(width_, Cell(true)));

  static std::mt19937 gen(std::random_device{}());
  std::uniform_int_distribution<> chance(0, 100);

  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      if ((x + y) % config::kSwampPatternDivisor == 0) {
        grid_[y][x].setMovementCost(config::kSwampMovementCost);
      }
      const int roll = chance(gen);
      if (roll < 2) {
        grid_[y][x].addStatus(StatusFactory::createRandom());
        grid_[y][x].addStatus(StatusFactory::createRandom());
      } else if (roll < 12) {
        grid_[y][x].addStatus(StatusFactory::createRandom());
      }
    }
  }
}

int GameField::getWidth() const { return width_; }
int GameField::getHeight() const { return height_; }

bool GameField::isWithinField(int x, int y) const {
  return x >= 0 && x < width_ && y >= 0 && y < height_;
}

Cell& GameField::getCell(int x, int y) {
  if (!isWithinField(x, y)) {
    throw std::out_of_range("Cell coordinates are out of field bounds");
  }
  return grid_[y][x];
}

const Cell& GameField::getCell(int x, int y) const {
  if (!isWithinField(x, y)) {
    throw std::out_of_range("Cell coordinates are out of field bounds");
  }
  return grid_[y][x];
}
GameField::MoveResult GameField::tryMoveRobot(
    Robot& robot, int newX, int newY, const std::vector<Robot*>& allRobots) {
  if (!isWithinField(newX, newY)) {
    emitGameError(robot.getName() + ": attempt to move outside field (" +
                  std::to_string(newX) + ", " + std::to_string(newY) + ")");
    return MoveResult::Failed;
  }
  if (!grid_[newY][newX].isPassable()) {
    emitGameError(robot.getName() + ": attempt to move to impassable cell (" +
                  std::to_string(newX) + ", " + std::to_string(newY) + ")");
    return MoveResult::Failed;
  }
  for (Robot* other : allRobots) {
    if (other != &robot && other->isAlive() && other->getX() == newX &&
        other->getY() == newY) {
      robot.interact(*other);
      return MoveResult::Interaction;
    }
  }
  robot.setPosition(newX, newY);
  applyCellStatus(robot, newX, newY);
  return MoveResult::Moved;
}

bool GameField::isVisibleNow(const Robot& player, int x, int y) const {
  if (!isWithinField(x, y)) {
    return false;
  }
  const int distance =
      std::abs(player.getX() - x) + std::abs(player.getY() - y);
  return distance <= player.getVisibilityRadius();
}

void GameField::updateVisibility(const Robot& player) {
  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      if (isVisibleNow(player, x, y)) {
        grid_[y][x].setVisited(true);
      }
    }
  }
}

bool GameField::isDiscovered(int x, int y) const {
  if (!isWithinField(x, y)) {
    return false;
  }
  return grid_[y][x].isVisited();
}

bool GameField::applyCellStatus(Robot& robot, int x, int y) {
  if (!isWithinField(x, y)) {
    return false;
  }
  auto status = grid_[y][x].popRandomStatus();
  if (!status) {
    return false;
  }
  robot.addStatus(std::move(status));
  return true;
}

bool GameField::isCellOccupied(int x, int y, const std::vector<Robot*>& robots,
                               const Robot* except) const {
  for (const Robot* robot : robots) {
    if (robot != except && robot != nullptr && robot->isAlive() &&
        robot->getX() == x && robot->getY() == y) {
      return true;
    }
  }
  return false;
}

void GameField::setLogger(ILogger* logger) { logger_ = logger; }

void GameField::emitGameError(const std::string& message) const {
  if (logger_ != nullptr) {
    logger_->logGameError(message);
  }
}