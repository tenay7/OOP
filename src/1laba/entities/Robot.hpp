#ifndef ROBOT_H
#define ROBOT_H

#include <memory>
#include <string>
#include <vector>

#include "GameConstants.hpp"
#include "IAbility.hpp"
#include "IStatus.hpp"

class GameField;
class ILogger; 

// Robot — боевая единица (игрок/враг/союзник). Хранит характеристики,
// поддерживает инварианты через сеттеры, реализует взаимодействие
// и владение способностями (ЛР №2).
class Robot {
 public:
  Robot(const std::string& name, int health, int attack, int energy,
        bool isEnemy, int x, int y,
        int visibilityRadius = config::kDefaultVisibilityRadius);

  std::string getName() const;
  int getHealthPoints() const;
  int getMaxHealthPoints() const;
  int getAttack() const;
  int getCurrentEnergy() const;
  int getMaxEnergy() const;
  int getCurrentXp() const;
  int getXpForRank() const;
  int getRank() const;
  int getX() const;
  int getY() const;
  int getSpeed() const;
  int getVisibilityRadius() const;

  void setHealthPoints(int health);
  void setMaxHealthPoints(int maxHealth);
  void setAttack(int attack);
  void setCurrentEnergy(int energy);
  void setMaxEnergy(int maxEnergy);
  void setCurrentXp(int xp);
  void setXpForRank(int xp);
  void setRank(int rank);
  void setPosition(int x, int y);
  void setSpeed(int speed);
  void setVisibilityRadius(int radius);

  void addXp(int xp);
  void recoverEnergy(int amount);
  void interact(Robot& other);

  // Способности (ЛР №2): владение и применение
  void addAbility(std::unique_ptr<IAbility> ability);
  bool useAbility(int index, GameField& field,
                  const std::vector<Robot*>& robots, int targetX, int targetY);
  const std::vector<std::unique_ptr<IAbility>>& abilities() const;

  // Боевые помощники: единые точки изменения здоровья и энергии
  bool spendEnergy(int amount);
  void takeDamage(int amount);
  void heal(int amount);
  void dealDamageTo(Robot& target, int damage);

  bool isEnemy() const;
  bool isAlive() const;

  int takePendingRankUps();
  bool hasAbility(const std::string& name) const;

  // Статусы (ЛР №2): делегирует обработку в StatusProcessor
  void addStatus(std::unique_ptr<IStatus> status);
  void processTurnStart();
  void processTurnEnd();
  bool tryUseAbility();
  void applyDamage(int& damage);
  bool canMove() const;
  const std::vector<std::unique_ptr<IStatus>>& statuses() const;
  void clearStatuses();

  int getPendingRankUps() const;
  void setPendingRankUps(int pending);

  // Логирование (ЛР3, доп. 3): сущность ничего не печатает сама.
  void setLogger(ILogger* logger);
  ILogger* logger() const;
  // Единая точка вывода игрового события робота.
  void emitGameInfo(const std::string& message) const;

 private:
  void checkRankUp();
  void increaseStats();

  std::string name_;
  int healthPoints_;
  int maxHealthPoints_;
  int attack_;
  int currentEnergy_;
  int maxEnergy_;
  int currentXp_;
  int xpForRank_;
  int rank_;
  bool isEnemy_;
  int x_;
  int y_;
  int speed_;
  int visibilityRadius_;
  int pendingRankUps_ = 0;
  std::vector<std::unique_ptr<IAbility>> abilities_;
  std::vector<std::unique_ptr<IStatus>> statuses_;
  ILogger* logger_ = nullptr;
};

#endif  // ROBOT_H