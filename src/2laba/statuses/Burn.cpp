#include "Burn.hpp"

#include <string>

#include "Robot.hpp"

Burn::Burn(int duration) : turnsLeft_(duration) {
  if (turnsLeft_ < 1) turnsLeft_ = 1;
}

std::string Burn::getName() const { return "Burn"; }
std::string Burn::describe() const {
  return "Burn: " + std::to_string(config::kBurnDamagePerTurn) +
         " dmg/turn for " + std::to_string(turnsLeft_) + " turns";
}

void Burn::onTurnStart(Robot& target) {
  if (turnsLeft_ > 0) {
    target.takeDamage(config::kBurnDamagePerTurn);
    target.emitGameInfo(target.getName() + " takes " +
                        std::to_string(config::kBurnDamagePerTurn) +
                        " burn damage!");
    turnsLeft_--;
  }
}

void Burn::onTurnEnd(Robot&) {}
bool Burn::onAbilityUse() { return false; }
void Burn::onDamage(int&) {}
bool Burn::isExpired() const { return turnsLeft_ <= 0; }

void Burn::stackWith(const IStatus& other) {
  if (const Burn* otherBurn = dynamic_cast<const Burn*>(&other)) {
    turnsLeft_ += otherBurn->turnsLeft_;
  }
}

std::unique_ptr<IStatus> Burn::clone() const {
  return std::make_unique<Burn>(*this);
}

int Burn::getStateValue() const { return turnsLeft_; }