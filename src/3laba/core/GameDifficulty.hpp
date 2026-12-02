#ifndef GAME_DIFFICULTY_HPP
#define GAME_DIFFICULTY_HPP

#include <random>

// Уровень сложности (ЛР3, доп. 1).
enum class Difficulty { Easy, Normal, Hard };

// DifficultySettings — множитель силы врагов + случайно выпавшие модификаторы.
// Хранится в GameBase, сериализуется SaveManager, читается контроллером/генераторами.
struct DifficultySettings {
  Difficulty level = Difficulty::Normal;
  int enemyStatPercent = 100;
  bool oneAbilityPerTurn = false;          // 1.a
  bool randomStatusEachTurn = false;       // 1.b
  bool keepStatusesBetweenLevels = false;  // 1.c
  bool noAbilityUpgrades = false;          // 1.d

  void applyLevel(Difficulty newLevel);
  void rollModifiers(std::mt19937& engine);
  int modifierCount() const;
};

#endif  // GAME_DIFFICULTY_HPP