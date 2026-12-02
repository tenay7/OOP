#include "GameBase.hpp"

#include <algorithm>
#include <utility>

GameBase::GameBase()
    : field_(config::kFieldWidth, config::kFieldHeight),
      result_(GameResult::Playing) {}

GameField& GameBase::field() { return field_; }
const GameField& GameBase::field() const { return field_; }

void GameBase::resetField(int width, int height) {
  field_ = GameField(width, height);
}

Robot* GameBase::findPlayer() {
  for (auto& robot : robots_) {
    if (robot && !robot->isEnemy() && robot->isAlive()) {
      return robot.get();
    }
  }
  return nullptr;
}

std::vector<Robot*> GameBase::getRobotPointers() const {
  std::vector<Robot*> pointers;
  pointers.reserve(robots_.size());
  for (const auto& robot : robots_) {
    pointers.push_back(robot.get());
  }
  return pointers;
}

const std::vector<std::unique_ptr<Robot>>& GameBase::robots() const {
  return robots_;
}

void GameBase::addRobot(std::unique_ptr<Robot> robot) {
  if (robot) {
    robot->setLogger(logger_);
    robots_.push_back(std::move(robot));
  }
}

void GameBase::clearEnemiesAndFactories() {
  robots_.erase(std::remove_if(robots_.begin(), robots_.end(),
                               [](const std::unique_ptr<Robot>& robot) {
                                 return !robot || robot->isEnemy();
                               }),
                robots_.end());
  factories_.clear();
}

void GameBase::clearLevel() {
  robots_.clear();
  factories_.clear();
}

std::vector<RobotFactory>& GameBase::factories() { return factories_; }
const std::vector<RobotFactory>& GameBase::factories() const {
  return factories_;
}

GameBase::GameResult GameBase::result() const { return result_; }
void GameBase::setResult(GameResult result) { result_ = result; }

void GameBase::setLogger(ILogger* logger) {
  logger_ = logger;
  field_.setLogger(logger);
  for (auto& robot : robots_) {
    if (robot) {
      robot->setLogger(logger);
    }
  }
}

ILogger* GameBase::logger() const { return logger_; }

const DifficultySettings& GameBase::difficulty() const { return difficulty_; }
void GameBase::setDifficulty(const DifficultySettings& s) { difficulty_ = s; }