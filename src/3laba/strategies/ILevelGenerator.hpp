#ifndef ILEVELGENERATOR_H
#define ILEVELGENERATOR_H

#include <optional>

class GameBase;

// Интерфейс генератора уровней (Strategy, ЛР №3).
// Реализации наполняют состояние GameBase и не знают о вводе/выводе.
class ILevelGenerator {
 public:
  virtual ~ILevelGenerator() = default;

  // Сгенерировать уровень номер levelNumber (начиная с 1).
  virtual void generateLevel(GameBase& game, int levelNumber) = 0;

  // Общее количество уровней; nullopt — бесконечный режим.
  virtual std::optional<int> totalLevels() const = 0;

  virtual int currentLevel() const = 0;
  // ЛР №3 (сохранение): восстановить номер текущего уровня при загрузке.
  virtual void setCurrentLevel(int levelNumber) = 0;
};

#endif  // ILEVELGENERATOR_H