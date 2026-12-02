#include "Overload.hpp"
#include "Robot.hpp"
#include <string>

std::string Overload::getName() const { return "Overload"; }
std::string Overload::describe() const { return "Overload: blocks next ability use"; }

void Overload::onTurnStart(Robot& /*target*/) {}
void Overload::onTurnEnd(Robot& /*target*/) {}
bool Overload::onAbilityUse() {
  if (isActive_) {
    isActive_ = false;
    return true; // заблокировал
  }
  return false;
}

void Overload::onDamage(int& /*damage*/) {}
bool Overload::isExpired() const { return !isActive_; }

void Overload::stackWith(const IStatus& /*other*/) {
 
}

std::unique_ptr<IStatus> Overload::clone() const { 
    return std::make_unique<Overload>(*this); 
}

Overload::Overload(bool isActive) : isActive_(isActive) {}

int Overload::getStateValue() const { return isActive_ ? 1 : 0; }