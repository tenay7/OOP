#include "Shield.hpp"
#include "Robot.hpp"
#include <string>

Shield::Shield(int blockAmount) : blockAmount_(blockAmount) {
  if (blockAmount_ < 0) blockAmount_ = 0;
}

std::string Shield::getName() const { return "Shield"; }
std::string Shield::describe() const { return "Shield: blocks " + std::to_string(blockAmount_) + " damage"; }

void Shield::onTurnStart(Robot& /*target*/) {}
void Shield::onTurnEnd(Robot& /*target*/) {}
bool Shield::onAbilityUse() { return false; }

void Shield::onDamage(int& damage) {
  if (damage <= blockAmount_) {
    blockAmount_ -= damage;
    damage = 0;
  } else {
    damage -= blockAmount_;
    blockAmount_ = 0;
  }
}

bool Shield::isExpired() const { return blockAmount_ <= 0; }

void Shield::stackWith(const IStatus& other) {
  if (const Shield* otherShield = dynamic_cast<const Shield*>(&other)) {
    blockAmount_ += otherShield->blockAmount_;
  }
}

std::unique_ptr<IStatus> Shield::clone() const { 
    return std::make_unique<Shield>(*this); 
}

int Shield::getStateValue() const { return blockAmount_; }