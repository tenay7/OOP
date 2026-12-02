#ifndef GAMECONSTANTS_H
#define GAMECONSTANTS_H

namespace config {

// Robot
constexpr int kMinStatValue = 1;
constexpr int kMinEnergyValue = 0;
constexpr int kInitialRank = 1;
constexpr int kInitialSpeed = 3;
constexpr int kDefaultVisibilityRadius = 3;
constexpr int kInitialXpForRank = 100;
constexpr int kXpForRankGrowthFactor = 2;
constexpr int kHealthPerRank = 10;
constexpr int kAttackPerRank = 3;
constexpr int kEnergyPerRank = 5;
constexpr int kHealDivisor = 2;
constexpr int kXpRewardForKill = 50;
constexpr int kXpPerDamage = 1;

// Cell
constexpr int kMinMovementCost = 1;
constexpr int kDefaultMovementCost = 1;

// GameField
constexpr int kMinFieldSize = 5;
constexpr int kMaxFieldSize = 30;
constexpr int kSwampPatternDivisor = 5;
constexpr int kSwampMovementCost = 2;

// RobotFactory
constexpr int kFactorySize = 2;
constexpr int kDefaultMaxSpawns = 3;
constexpr int kFactoryBotHealth = 50;
constexpr int kFactoryBotAttack = 8;
constexpr int kFactoryBotEnergy = 30;

// Game / GameController
constexpr int kFieldWidth = 10;
constexpr int kFieldHeight = 10;
constexpr int kEnergyRegenPerTurn = 10;

// Abilities
constexpr int kMeleeEnergyCost = 10;
constexpr int kMeleeInitialRadius = 1;
constexpr int kMeleeRadiusPerUpgrade = 1;

constexpr int kRangedEnergyCost = 15;
constexpr int kRangedRadius = 3;
constexpr int kRangedDamagePerUpgrade = 5;

constexpr int kHealEnergyCost = 10;
constexpr int kHealInitialAmount = 20;
constexpr int kHealAmountPerUpgrade = 10;

constexpr int kTeleportRadius = 5;
constexpr int kTeleportInitialEnergyCost = 20;
constexpr int kTeleportEnergyDiscount = 5;
constexpr int kTeleportMinEnergyCost = 5;

// Statuses
constexpr int kSlowDuration = 1;
constexpr int kBurnDuration = 3;
constexpr int kBurnDamagePerTurn = 10;
constexpr int kShieldBlockAmount = 20;

// Индексы способностей в AbilityFactory::createByIndex.
constexpr int kAbilityMeleeStrike = 0;
constexpr int kAbilityRangedStrike = 1;
constexpr int kAbilityHeal = 2;
constexpr int kAbilityTeleport = 3;
constexpr int kAbilityCount = 4;

// Индексы статусов в StatusFactory::createByIndex.
constexpr int kStatusSlow = 0;
constexpr int kStatusOverload = 1;
constexpr int kStatusBurn = 2;
constexpr int kStatusShield = 3;
constexpr int kStatusCount = 4;

// SaveManager
constexpr const char* kSaveFilePath = "saves/save.txt";
constexpr int kEndlessModeTag = -1;  // тег режима «бесконечность» в сохранении
constexpr int kFixedFileModeTag = -2;  // фиксированные уровни из файла

// Logging (ЛР3, доп. 3)
constexpr const char* kLogDir = "logs";
constexpr const char* kLogSingleFile = "logs/game.log";
constexpr const char* kLogInfoFile = "logs/info.log";
constexpr const char* kLogErrorFile = "logs/errors.log";
constexpr bool kSplitLogFiles =
    false;  // true — информация и ошибки в разных файлах

// Difficulty (ЛР3, доп. 1)
constexpr int kEasyEnemyStatPercent = 80;
constexpr int kNormalEnemyStatPercent = 100;
constexpr int kHardEnemyStatPercent = 130;
constexpr int kEasyModifierChance = 10;  // % на каждый модификатор
constexpr int kNormalModifierChance = 25;
constexpr int kHardModifierChance = 45;

// Visualization (ЛР3, доп. 2)
constexpr bool kUseFileRenderScheme = false;
}  // namespace config

#endif  // GAMECONSTANTS_H