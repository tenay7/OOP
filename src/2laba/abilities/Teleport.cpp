#include "Teleport.hpp"

#include <cmath>
#include <string>

#include "GameField.hpp"
#include "Robot.hpp"

std::string Teleport::getName() const { return "Teleport"; }

std::string Teleport::describe() const {
  return "Teleport: move to free cell in radius " +
         std::to_string(config::kTeleportRadius) + ", cost " +
         std::to_string(getEnergyCost()) + " energy";
}

int Teleport::getEnergyCost() const { return energyCost_; }

bool Teleport::requiresTarget() const { return true; }

bool Teleport::canUse(const Robot& owner, const GameField& field,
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
  if (distance > config::kTeleportRadius) {
    return false;
  }
  if (!field.getCell(targetX, targetY).isPassable()) {
    return false;
  }
  if (field.isCellOccupied(targetX, targetY, robots)) return false;
  return true;
}

void Teleport::use(Robot& owner, GameField& field,
                   const std::vector<Robot*>& /*robots*/, int targetX,
                   int targetY) {
  owner.emitGameInfo(owner.getName() + " teleports to (" +
                     std::to_string(targetX) + ", " + std::to_string(targetY) +
                     ")!");
  owner.setPosition(targetX, targetY);
  if (field.applyCellStatus(owner, targetX, targetY)) {
    owner.emitGameInfo(owner.getName() + " stepped on a status cell!");
  }
}

void Teleport::upgrade() {
  energyCost_ -= config::kTeleportEnergyDiscount;
  if (energyCost_ < config::kTeleportMinEnergyCost) {
    energyCost_ = config::kTeleportMinEnergyCost;
  }
}

Teleport::Teleport(int energyCost)
    : energyCost_(energyCost < config::kTeleportMinEnergyCost
                      ? config::kTeleportMinEnergyCost
                      : (energyCost > config::kTeleportInitialEnergyCost
                             ? config::kTeleportInitialEnergyCost
                             : energyCost)) {}

int Teleport::getUpgradeParam() const { return energyCost_; }