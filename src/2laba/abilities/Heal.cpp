#include "Heal.hpp"

#include <algorithm>
#include <memory>
#include <string>

#include "GameField.hpp"
#include "Robot.hpp"
#include "Shield.hpp"

std::string Heal::getName() const { return "Heal"; }

std::string Heal::describe() const {
  return "Heal: restore " + std::to_string(amount_) + " HP, cost " +
         std::to_string(getEnergyCost()) + " energy";
}

int Heal::getEnergyCost() const { return config::kHealEnergyCost; }

bool Heal::requiresTarget() const { return false; }

bool Heal::canUse(const Robot& owner, const GameField& /*field*/,
                  const std::vector<Robot*>& /*robots*/, int /*targetX*/,
                  int /*targetY*/) const {
  return owner.getCurrentEnergy() >= getEnergyCost();
}

void Heal::use(Robot& owner, GameField& /*field*/,
               const std::vector<Robot*>& /*robots*/, int /*targetX*/,
               int /*targetY*/) {
  owner.emitGameInfo(owner.getName() + " uses Heal!");
  int excess = std::max(
      0, (owner.getHealthPoints() + amount_) - owner.getMaxHealthPoints());
  owner.heal(amount_);
  if (excess > 0) {
    owner.addStatus(std::make_unique<Shield>(excess));
    owner.emitGameInfo(owner.getName() + " gains a Shield of " +
                       std::to_string(excess) + " from overheal!");
  }
}

void Heal::upgrade() { amount_ += config::kHealAmountPerUpgrade; }

Heal::Heal(int amount)
    : amount_(amount < config::kMinStatValue ? config::kMinStatValue : amount) {
}

int Heal::getUpgradeParam() const { return amount_; }