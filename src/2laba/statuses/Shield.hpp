#ifndef SHIELD_H
#define SHIELD_H

#include <memory>

#include "GameConstants.hpp"
#include "IStatus.hpp"

// Shield — "Щит": блокирует фиксированное количество урона.
// При получении нескольких — количество блокируемого урона суммируется.
class Shield : public IStatus {
 public:
  explicit Shield(int blockAmount = config::kShieldBlockAmount);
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
  int blockAmount_;
};

#endif  // SHIELD_H