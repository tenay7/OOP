#include "RangedStrike.hpp"

#include <cmath>
#include <string>

#include "GameField.hpp"
#include "Robot.hpp"
#include "StatusFactory.hpp"

std::string RangedStrike::getName() const { return "Ranged Strike"; }

std::string RangedStrike::describe() const {
  return "Ranged Strike: damage one robot in radius " +
         std::to_string(config::kRangedRadius) + ", bonus damage " +
         std::to_string(bonusDamage_) + ", cost " +
         std::to_string(getEnergyCost()) + " energy";
}

int RangedStrike::getEnergyCost() const { return config::kRangedEnergyCost; }

bool RangedStrike::requiresTarget() const { return true; }

bool RangedStrike::canUse(const Robot& owner, const GameField& field,
                          const std::vector<Robot*>& robots, int targetX,
                          int targetY) const {
  if (owner.getCurrentEnergy() < getEnergyCost()) {
    return false;
  }
  if (!field.isWithinField(targetX, targetY)) {
    return false;
  }
  const int distance =
      std::abs(targetX - owner.getX()) + std::abs(targetY - owner.getY());
  if (distance > config::kRangedRadius) {
    return false;
  }
  for (const Robot* robot : robots) {
    if (robot != &owner && robot->isAlive() && robot->getX() == targetX &&
        robot->getY() == targetY) {
      return true;
    }
  }
  return false;
}

void RangedStrike::use(Robot& owner, GameField& /*field*/,
                       const std::vector<Robot*>& robots, int targetX,
                       int targetY) {
  for (Robot* robot : robots) {
    if (robot != &owner && robot->isAlive() && robot->getX() == targetX &&
        robot->getY() == targetY) {
      owner.emitGameInfo(owner.getName() + " uses Ranged Strike on " +
                         robot->getName() + "!");
      owner.dealDamageTo(*robot, owner.getAttack() + bonusDamage_);
      if (robot->isAlive()) {
        robot->addStatus(StatusFactory::createByIndex(config::kStatusBurn));
        owner.emitGameInfo(robot->getName() + " is Burning!");
      }
      return;
    }
  }
}

void RangedStrike::upgrade() {
  bonusDamage_ += config::kRangedDamagePerUpgrade;
}

RangedStrike::RangedStrike(int bonusDamage)
    : bonusDamage_(bonusDamage < 0 ? 0 : bonusDamage) {}

int RangedStrike::getUpgradeParam() const { return bonusDamage_; }