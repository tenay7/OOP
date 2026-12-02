#ifndef BURN_H
#define BURN_H
#include <memory>

#include "GameConstants.hpp"
#include "IStatus.hpp"

// Burn — "Горение": наносит урон в начале хода. Длительность задается.
// При получении нескольких — длительность продлевается.
class Burn : public IStatus {
 public:
  explicit Burn(int duration = config::kBurnDuration);
  std::string getName() const override;
  std::string describe() const override;
  void onTurnStart(Robot& target) override;
  void onTurnEnd(Robot& target) override;
  bool onAbilityUse() override;
  void onDamage(int& damage) override;
  bool isExpired() const override;
  void stackWith(const IStatus& other) override;
  std::unique_ptr<IStatus> clone() const override;
  int getStateValue() const override;

 private:
  int turnsLeft_;
};

#endif  // BURN_H