#ifndef MELEE_STRIKE_H
#define MELEE_STRIKE_H

#include "GameConstants.hpp"
#include "IAbility.hpp"

// MeleeStrike — "Удар вокруг": урон всем роботам в радиусе
// (кроме владельца). Улучшение увеличивает радиус.
class MeleeStrike : public IAbility {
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
  explicit MeleeStrike(int radius = config::kMeleeInitialRadius);
  int getUpgradeParam() const override;
  private:
  int radius_;
};

#endif  // MELEE_STRIKE_H