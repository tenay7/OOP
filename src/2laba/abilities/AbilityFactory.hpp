#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H

#include <memory>

#include "IAbility.hpp"

// AbilityFactory — единственная точка создания способностей.
// Статические методы оправданы: фабрике не нужно состояние.
class AbilityFactory {
 public:
  static int abilitiesCount();
  static std::unique_ptr<IAbility> createByIndex(int index);
  static std::unique_ptr<IAbility> createRandomEnemyAbility();
    // создание способности с восстановленным параметром улучшения
  static std::unique_ptr<IAbility> createByIndex(int index, int upgradeParam);
  // индекс типа по имени (для записи в файл)
  static int indexByName(const std::string& name);
};

#endif  // ABILITY_FACTORY_H