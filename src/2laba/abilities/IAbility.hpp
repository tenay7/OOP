#ifndef IABILITY_H
#define IABILITY_H

#include <string>
#include <vector>

class Robot;
class GameField;

// IAbility — интерфейс способности робота (ЛР №2).
// Не хранит состояния: только публичные чисто виртуальные методы.
class IAbility {
 public:
  virtual ~IAbility() = default;

  virtual std::string getName() const = 0;
  virtual std::string describe() const = 0;
  virtual int getEnergyCost() const = 0;
  virtual bool requiresTarget() const = 0;

  // Проверка БЕЗ побочных эффектов
  virtual bool canUse(const Robot& owner, const GameField& field,
                      const std::vector<Robot*>& robots, int targetX,
                      int targetY) const = 0;

  // Применение: энергию списывает Robot::useAbility, не способность
  virtual void use(Robot& owner, GameField& field,
                   const std::vector<Robot*>& robots, int targetX,
                   int targetY) = 0;
  virtual int getUpgradeParam() const = 0;
  virtual void upgrade() = 0;
};

#endif  // IABILITY_H