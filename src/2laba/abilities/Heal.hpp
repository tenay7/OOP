#ifndef HEAL_H
#define HEAL_H

#include "GameConstants.hpp"
#include "IAbility.hpp"

// Heal — "Лечение": восстанавливает фиксированное количество здоровья
// владельцу. Улучшение увеличивает количество лечения.
class Heal : public IAbility {
 public:
  std::string getName() const override;
  std::string describe() const override;
  int getEnergyCost() const override;
  bool requiresTarget() const override;
  bool canUse(const Robot& owner, const GameField& field,
              const std::vector<Robot*>& robots, int targetX,
              int targetY) const override;
  void use(Robot& owner, GameField& field,
         const std::vector<Robot*>& robots, int targetX,
         int targetY) override;
  void upgrade() override;
  explicit Heal(int amount = config::kHealInitialAmount);
  int getUpgradeParam() const override;

 private:
  int amount_;
};

#endif  // HEAL_H