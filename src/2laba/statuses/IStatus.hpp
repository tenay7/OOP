#ifndef ISTATUS_H
#define ISTATUS_H

#include <memory>
#include <string>

class Robot;

// IStatus — интерфейс статуса (ЛР №2).
// Не хранит общего состояния, только контракт.
class IStatus {
 public:
  virtual ~IStatus() = default;

  virtual std::string getName() const = 0;
  virtual std::string describe() const = 0;

  virtual void onTurnStart(Robot& target) = 0;
  virtual void onTurnEnd(Robot& target) = 0;

  virtual bool onAbilityUse() = 0;
  virtual void onDamage(int& damage) = 0;

  virtual bool isExpired() const = 0;
  virtual void stackWith(const IStatus& other) = 0;

  // Prototype: глубокое копирование для Rule of Five в Cell
  virtual std::unique_ptr<IStatus> clone() const = 0;

  virtual int getStateValue() const = 0;
};

#endif  // ISTATUS_H