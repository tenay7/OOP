#include "GameDifficulty.hpp"

#include "GameConstants.hpp"

void DifficultySettings::applyLevel(Difficulty newLevel) {
  level = newLevel;
  switch (level) {
    case Difficulty::Easy:
      enemyStatPercent = config::kEasyEnemyStatPercent;
      break;
    case Difficulty::Normal:
      enemyStatPercent = config::kNormalEnemyStatPercent;
      break;
    case Difficulty::Hard:
      enemyStatPercent = config::kHardEnemyStatPercent;
      break;
  }
}

void DifficultySettings::rollModifiers(std::mt19937& engine) {
  const int chance = (level == Difficulty::Easy)
                         ? config::kEasyModifierChance
                         : (level == Difficulty::Normal)
                               ? config::kNormalModifierChance
                               : config::kHardModifierChance;
  std::uniform_int_distribution<int> roll(0, 99);
  oneAbilityPerTurn = roll(engine) < chance;
  randomStatusEachTurn = roll(engine) < chance;
  keepStatusesBetweenLevels = roll(engine) < chance;
  noAbilityUpgrades = roll(engine) < chance;

  // На Hard гарантируем хотя бы один модификатор.
  if (level == Difficulty::Hard && modifierCount() == 0) {
    std::uniform_int_distribution<int> pick(0, 3);
    switch (pick(engine)) {
      case 0: oneAbilityPerTurn = true; break;
      case 1: randomStatusEachTurn = true; break;
      case 2: keepStatusesBetweenLevels = true; break;
      default: noAbilityUpgrades = true; break;
    }
  }
}

int DifficultySettings::modifierCount() const {
  return (oneAbilityPerTurn ? 1 : 0) + (randomStatusEachTurn ? 1 : 0) +
         (keepStatusesBetweenLevels ? 1 : 0) + (noAbilityUpgrades ? 1 : 0);
}