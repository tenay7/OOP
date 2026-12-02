#include "MeleeStrike.hpp"

#include <cmath>
#include <string>

#include "GameField.hpp"
#include "Robot.hpp"
#include "StatusFactory.hpp"

std::string MeleeStrike::getName() const { return "Melee Strike"; }

std::string MeleeStrike::describe() const {
  return "Melee Strike: damage all robots in radius " +
         std::to_string(radius_) + ", cost " + std::to_string(getEnergyCost()) +
         " energy";
}

int MeleeStrike::getEnergyCost() const { return config::kMeleeEnergyCost; }

bool MeleeStrike::requiresTarget() const { return false; }

bool MeleeStrike::canUse(const Robot& owner, const GameField& /*field*/,
                         const std::vector<Robot*>& robots, int /*targetX*/,
                         int /*targetY*/) const {
  if (owner.getCurrentEnergy() < getEnergyCost()) {
    return false;
  }
  for (const Robot* robot : robots) {
    if (robot == &owner || !robot->isAlive()) {
      continue;
    }
    const int distance = std::abs(robot->getX() - owner.getX()) +
                         std::abs(robot->getY() - owner.getY());
    if (distance <= radius_) {
      return true;
    }
  }
  return false;
}

void MeleeStrike::use(Robot& owner, GameField&,
                      const std::vector<Robot*>& robots, int, int) {
  owner.emitGameInfo(owner.getName() + " uses Melee Strike (radius " +
                     std::to_string(radius_) + ")!");
  for (Robot* robot : robots) {
    if (robot == &owner || !robot->isAlive()) {
      continue;
    }
    const int distance = std::abs(robot->getX() - owner.getX()) +
                         std::abs(robot->getY() - owner.getY());
    if (distance <= radius_) {
      owner.dealDamageTo(*robot, owner.getAttack());
      if (robot->isAlive()) {
        robot->addStatus(StatusFactory::createByIndex(config::kStatusOverload));
        owner.emitGameInfo(robot->getName() + " is Overloaded!");
      }
    }
  }
}

void MeleeStrike::upgrade() { radius_ += config::kMeleeRadiusPerUpgrade; }

MeleeStrike::MeleeStrike(int radius)
    : radius_(radius < config::kMeleeInitialRadius ? config::kMeleeInitialRadius
                                                   : radius) {}
int MeleeStrike::getUpgradeParam() const { return radius_; }