#include "RobotFactory.hpp"

#include <stdexcept>
#include <string>

#include "AbilityFactory.hpp"

RobotFactory::RobotFactory(int x, int y, int spawnPeriod, int maxSpawns)
    : x_(x),
      y_(y),
      spawnPeriod_(spawnPeriod < 1 ? 1 : spawnPeriod),
      maxSpawns_(maxSpawns < 0 ? 0 : maxSpawns),
      turnsLeft_(spawnPeriod_),
      spawnedCount_(0) {}

void RobotFactory::placeOnField(GameField& field) {
  if (!field.isWithinField(x_, y_) ||
      !field.isWithinField(x_ + config::kFactorySize - 1,
                           y_ + config::kFactorySize - 1)) {
    throw std::invalid_argument("Factory does not fit on the field");
  }
  for (int dy = 0; dy < config::kFactorySize; ++dy) {
    for (int dx = 0; dx < config::kFactorySize; ++dx) {
      field.getCell(x_ + dx, y_ + dy).setPassable(false);
    }
  }
}

std::unique_ptr<Robot> RobotFactory::update(GameField& field,
                                            const std::vector<Robot*>& robots) {
  // Единая точка проверки лимита — без дублирования условия
  if (isExhausted()) {
    return nullptr;
  }
  if (--turnsLeft_ > 0) {
    return nullptr;
  }
  auto enemy = trySpawnEnemy(field, robots);
  if (enemy) {
    ++spawnedCount_;
    turnsLeft_ = spawnPeriod_;
  }
  return enemy;
}

bool RobotFactory::isExhausted() const { return spawnedCount_ >= maxSpawns_; }

bool RobotFactory::coversCell(int x, int y) const {
  return x >= x_ && x < x_ + config::kFactorySize && y >= y_ &&
         y < y_ + config::kFactorySize;
}

std::unique_ptr<Robot> RobotFactory::trySpawnEnemy(
    GameField& field, const std::vector<Robot*>& robots) {
  for (int dy = -1; dy <= config::kFactorySize; ++dy) {
    for (int dx = -1; dx <= config::kFactorySize; ++dx) {
      if (dx >= 0 && dx < config::kFactorySize && dy >= 0 &&
          dy < config::kFactorySize) {
        continue;
      }
      const int spawnX = x_ + dx;
      const int spawnY = y_ + dy;
      if (isFreeCell(spawnX, spawnY, field, robots)) {
        auto enemy = std::make_unique<Robot>(
            "FactoryBot" + std::to_string(spawnedCount_ + 1),
            config::kFactoryBotHealth * enemyStatPercent_ / 100,
            config::kFactoryBotAttack * enemyStatPercent_ / 100,
            config::kFactoryBotEnergy * enemyStatPercent_ / 100, true, spawnX,
            spawnY);
        enemy->addAbility(AbilityFactory::createRandomEnemyAbility());
        return enemy;
      }
    }
  }
  return nullptr;
}

bool RobotFactory::isFreeCell(int x, int y, const GameField& field,
                              const std::vector<Robot*>& robots) const {
  if (!field.isWithinField(x, y)) return false;
  if (!field.getCell(x, y).isPassable()) return false;
  if (field.isCellOccupied(x, y, robots)) return false;
  return true;
}

int RobotFactory::getX() const { return x_; }
int RobotFactory::getY() const { return y_; }

int RobotFactory::getSpawnPeriod() const { return spawnPeriod_; }
int RobotFactory::getMaxSpawns() const { return maxSpawns_; }
int RobotFactory::getTurnsLeft() const { return turnsLeft_; }
int RobotFactory::getSpawnedCount() const { return spawnedCount_; }

void RobotFactory::setTurnsLeft(int turnsLeft) {
  turnsLeft_ = turnsLeft < 1 ? 1 : turnsLeft;
}

void RobotFactory::setSpawnedCount(int spawnedCount) {
  if (spawnedCount < 0) {
    spawnedCount = 0;
  }
  if (spawnedCount > maxSpawns_) {
    spawnedCount = maxSpawns_;
  }
  spawnedCount_ = spawnedCount;
}

void RobotFactory::setEnemyStatPercent(int percent) {
  enemyStatPercent_ = percent < 1 ? 1 : percent;
}