#ifndef TELEPORT_H
#define TELEPORT_H

#include "GameConstants.hpp"
#include "IAbility.hpp"

// Teleport — "Телепортация": перемещение на проходимую свободную
// клетку в радиусе 5. Улучшение снижает стоимость энергии.
class Teleport : public IAbility {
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
  explicit Teleport(int energyCost = config::kTeleportInitialEnergyCost);
  int getUpgradeParam() const override;

 private:
  int energyCost_;
};

#endif  // TELEPORT_H