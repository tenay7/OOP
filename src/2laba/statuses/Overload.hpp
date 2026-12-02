#ifndef OVERLOAD_H
#define OVERLOAD_H

#include <memory>

#include "IStatus.hpp"

// Overload — "Перегрузка": запрещает использование способностей.
// Пропадает при первой же попытке каста. Несколько перегрузок = одна.
class Overload : public IStatus {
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
  explicit Overload(bool isActive = true);
  int getStateValue() const override;

 private:
  bool isActive_;
};

#endif  // OVERLOAD_H