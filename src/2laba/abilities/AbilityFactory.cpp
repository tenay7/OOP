#include "AbilityFactory.hpp"

#include <random>

#include "GameConstants.hpp"
#include "Heal.hpp"
#include "MeleeStrike.hpp"
#include "RangedStrike.hpp"
#include "Teleport.hpp"

int AbilityFactory::abilitiesCount() { return config::kAbilityCount; }

std::unique_ptr<IAbility> AbilityFactory::createByIndex(int index) {
  switch (index) {
    case config::kAbilityMeleeStrike:
      return std::make_unique<MeleeStrike>();
    case config::kAbilityRangedStrike:
      return std::make_unique<RangedStrike>();
    case config::kAbilityHeal:
      return std::make_unique<Heal>();
    case config::kAbilityTeleport:
      return std::make_unique<Teleport>();
    default:
      return nullptr;
  }
}
std::unique_ptr<IAbility> AbilityFactory::createByIndex(int index,
                                                        int upgradeParam) {
  switch (index) {
    case config::kAbilityMeleeStrike:
      return std::make_unique<MeleeStrike>(upgradeParam);
    case config::kAbilityRangedStrike:
      return std::make_unique<RangedStrike>(upgradeParam);
    case config::kAbilityHeal:
      return std::make_unique<Heal>(upgradeParam);
    case config::kAbilityTeleport:
      return std::make_unique<Teleport>(upgradeParam);
    default:
      return nullptr;
  }
}

int AbilityFactory::indexByName(const std::string& name) {
  for (int i = 0; i < abilitiesCount(); ++i) {
    if (createByIndex(i)->getName() == name) {
      return i;
    }
  }
  return -1;
}

std::unique_ptr<IAbility> AbilityFactory::createRandomEnemyAbility() {
  static std::mt19937 generator(std::random_device{}());
  std::uniform_int_distribution<int> distribution(config::kAbilityHeal,
                                                  config::kAbilityTeleport);
  return createByIndex(distribution(generator));
}