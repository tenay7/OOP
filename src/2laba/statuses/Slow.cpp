#include "Slow.hpp"

#include <string>

#include "Robot.hpp"

std::string Slow::getName() const { return "Slow"; }
std::string Slow::describe() const {
  return "Slow: no movement for " + std::to_string(turnsLeft_) + " turn(s)";
}

void Slow::onTurnStart(Robot& /*target*/) {}
void Slow::onTurnEnd(Robot& /*target*/) {
  if (turnsLeft_ > 0) turnsLeft_--;
}
bool Slow::onAbilityUse() { return false; }
void Slow::onDamage(int& /*damage*/) {}
bool Slow::isExpired() const { return turnsLeft_ <= 0; }

void Slow::stackWith(const IStatus& other) {
  if (const Slow* otherSlow = dynamic_cast<const Slow*>(&other)) {
    turnsLeft_ += otherSlow->turnsLeft_;
  }
}
std::unique_ptr<IStatus> Slow::clone() const {
  return std::make_unique<Slow>(*this);
}

Slow::Slow(int turns) : turnsLeft_(turns < 1 ? 1 : turns) {}

int Slow::getStateValue() const { return turnsLeft_; }