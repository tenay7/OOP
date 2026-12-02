#ifndef RANGED_STRIKE_H
#define RANGED_STRIKE_H

#include "GameConstants.hpp"
#include "IAbility.hpp"

// RangedStrike — "Дальний удар": урон одному роботу в радиусе 3.
// Улучшение увеличивает урон.
class RangedStrike : public IAbility {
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
  explicit RangedStrike(int bonusDamage = 0);
  int getUpgradeParam() const override;

 private:
  int bonusDamage_;
};

#endif  // RANGED_STRIKE_H