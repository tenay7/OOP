#ifndef SLOW_H
#define SLOW_H

#include <memory> 

#include "GameConstants.hpp"
#include "IStatus.hpp"

// Slow — "Замедление": запрещает передвижение. Длится 1 ход.
// При получении нескольких — длительность суммируется.
class Slow : public IStatus {
 public:
  std::string getName() const override;
  std::string describe() const override;
  void onTurnStart(Robot& target) override;
  void onTurnEnd(Robot& target) override;
  bool onAbilityUse() override;
  void onDamage(int& damage) override;
  bool isExpired() const override;
  void stackWith(const IStatus& other) override;
  std::unique_ptr<IStatus> clone() const override;
  explicit Slow(int turns = config::kSlowDuration);
  int getStateValue() const override;

 private:
  int turnsLeft_;
};

#endif  // SLOW_H