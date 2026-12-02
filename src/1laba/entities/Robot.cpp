#include "Robot.hpp"

#include <utility>

#include "ILogger.hpp"
#include "StatusProcessor.hpp"

// Конструктор с инициализацией инвариантов характеристик
Robot::Robot(const std::string& name, int health, int attack, int energy,
             bool isEnemy, int x, int y, int visibilityRadius)
    : name_(name),
      healthPoints_(health),
      maxHealthPoints_(health),
      attack_(attack),
      currentEnergy_(energy),
      maxEnergy_(energy),
      currentXp_(0),
      xpForRank_(config::kInitialXpForRank),
      rank_(config::kInitialRank),
      isEnemy_(isEnemy),
      x_(x),
      y_(y),
      speed_(config::kInitialSpeed),
      visibilityRadius_(visibilityRadius) {
  if (healthPoints_ < config::kMinStatValue)
    healthPoints_ = config::kMinStatValue;
  if (attack_ < config::kMinStatValue) attack_ = config::kMinStatValue;
  if (currentEnergy_ < config::kMinEnergyValue)
    currentEnergy_ = config::kMinEnergyValue;
  if (maxHealthPoints_ < healthPoints_) maxHealthPoints_ = healthPoints_;
  if (maxEnergy_ < currentEnergy_) maxEnergy_ = currentEnergy_;
  if (speed_ < config::kMinStatValue) speed_ = config::kMinStatValue;
  if (visibilityRadius_ < config::kMinStatValue)
    visibilityRadius_ = config::kMinStatValue;
}

// === Геттеры ===
std::string Robot::getName() const { return name_; }
int Robot::getHealthPoints() const { return healthPoints_; }
int Robot::getMaxHealthPoints() const { return maxHealthPoints_; }
int Robot::getAttack() const { return attack_; }
int Robot::getCurrentEnergy() const { return currentEnergy_; }
int Robot::getMaxEnergy() const { return maxEnergy_; }
int Robot::getCurrentXp() const { return currentXp_; }
int Robot::getXpForRank() const { return xpForRank_; }
int Robot::getRank() const { return rank_; }
int Robot::getX() const { return x_; }
int Robot::getY() const { return y_; }
int Robot::getSpeed() const { return speed_; }
int Robot::getVisibilityRadius() const { return visibilityRadius_; }

// === Сеттеры с поддержанием инвариантов ===
void Robot::setHealthPoints(int health) {
  if (health < 0) {
    healthPoints_ = 0;
  } else if (health > maxHealthPoints_) {
    healthPoints_ = maxHealthPoints_;
  } else {
    healthPoints_ = health;
  }
}

void Robot::setMaxHealthPoints(int maxHealth) {
  if (maxHealth >= config::kMinStatValue) {
    maxHealthPoints_ = maxHealth;
    if (healthPoints_ > maxHealthPoints_) {
      healthPoints_ = maxHealthPoints_;
    }
  }
}

void Robot::setAttack(int attack) {
  if (attack >= config::kMinStatValue) attack_ = attack;
}

void Robot::setCurrentEnergy(int energy) {
  if (energy < 0) {
    currentEnergy_ = 0;
  } else if (energy > maxEnergy_) {
    currentEnergy_ = maxEnergy_;
  } else {
    currentEnergy_ = energy;
  }
}

void Robot::setMaxEnergy(int maxEnergy) {
  if (maxEnergy >= 0) {
    maxEnergy_ = maxEnergy;
    if (currentEnergy_ > maxEnergy_) {
      currentEnergy_ = maxEnergy_;
    }
  }
}

void Robot::setCurrentXp(int xp) {
  if (xp < 0) {
    currentXp_ = 0;
  } else {
    currentXp_ = xp;
  }
}

void Robot::setXpForRank(int xp) {
  if (xp > 0) xpForRank_ = xp;
}

void Robot::setRank(int rank) {
  if (rank < config::kInitialRank) {
    rank_ = config::kInitialRank;
  } else {
    rank_ = rank;
  }
}

void Robot::setPosition(int x, int y) {
  if (x >= 0 && y >= 0) {
    x_ = x;
    y_ = y;
  }
}

void Robot::setSpeed(int speed) {
  if (speed >= config::kMinStatValue) speed_ = speed;
}

void Robot::setVisibilityRadius(int radius) {
  if (radius >= config::kMinStatValue) visibilityRadius_ = radius;
}

// === Прогрессия ранга ===
void Robot::addXp(int xp) {
  if (xp >= 0) {
    currentXp_ += xp;
    checkRankUp();
  }
}

void Robot::checkRankUp() {
  while (currentXp_ >= xpForRank_) {
    rank_++;
    pendingRankUps_++;
    currentXp_ -= xpForRank_;
    increaseStats();
    xpForRank_ *= config::kXpForRankGrowthFactor;
    emitGameInfo(name_ + " reached rank " + std::to_string(rank_));
  }
}

void Robot::increaseStats() {
  maxHealthPoints_ += config::kHealthPerRank;
  healthPoints_ = maxHealthPoints_;
  attack_ += config::kAttackPerRank;
  maxEnergy_ += config::kEnergyPerRank;
  currentEnergy_ = maxEnergy_;
}

// === Энергия и здоровье: единые точки изменения ===
void Robot::recoverEnergy(int amount) {
  if (amount > 0) {
    setCurrentEnergy(currentEnergy_ + amount);
  }
}

bool Robot::spendEnergy(int amount) {
  if (amount < 0 || currentEnergy_ < amount) {
    return false;
  }
  currentEnergy_ -= amount;
  return true;
}

void Robot::takeDamage(int amount) {
  if (amount > 0) {
    setHealthPoints(healthPoints_ - amount);
  }
}

void Robot::heal(int amount) {
  if (amount > 0) {
    setHealthPoints(healthPoints_ + amount);
    emitGameInfo(name_ + " restores " + std::to_string(amount) +
                 " HP! HP: " + std::to_string(healthPoints_) + "/" +
                 std::to_string(maxHealthPoints_));
  }
}

// === Бой: единая точка нанесения урона ===
// Сообщение, опыт за урон и за убийство — без дублирования в
// interact/способностях.
void Robot::dealDamageTo(Robot& target, int damage) {
  if (damage <= 0 || !target.isAlive()) {
    return;
  }

  int finalDamage = damage;
  // Щиты и другие статусы могут изменить finalDamage через ссылку
  target.applyDamage(finalDamage);

  if (finalDamage > 0) {
    target.takeDamage(finalDamage);
    emitGameInfo(name_ + " deals " + std::to_string(finalDamage) +
                 " damage to " + target.getName() + "! " + target.getName() +
                 " HP: " + std::to_string(target.getHealthPoints()) + "/" +
                 std::to_string(target.getMaxHealthPoints()));
    addXp(finalDamage * config::kXpPerDamage);
  } else {
    emitGameInfo(name_ + " attacks " + target.getName() +
                 " but Shield blocked all damage!");
  }

  if (!target.isAlive()) {
    emitGameInfo(target.getName() + " destroyed! +" +
                 std::to_string(config::kXpRewardForKill) + " XP");
    addXp(config::kXpRewardForKill);
  }
}

void Robot::interact(Robot& other) {
  if (!isAlive() || !other.isAlive()) {
    return;
  }
  if (isEnemy_ != other.isEnemy_) {
    dealDamageTo(other, attack_);
  } else {
    other.heal(attack_ / config::kHealDivisor);
  }
}

// === Способности (ЛР №2) ===
void Robot::addAbility(std::unique_ptr<IAbility> ability) {
  if (ability != nullptr) {
    abilities_.push_back(std::move(ability));
  }
}

const std::vector<std::unique_ptr<IAbility>>& Robot::abilities() const {
  return abilities_;
}

// Сигнатура изменена: const vector<Robot*>& для работы с временным объектом
// из Game::getRobotPointers()
bool Robot::useAbility(int index, GameField& field,
                       const std::vector<Robot*>& robots, int targetX,
                       int targetY) {
  if (index < 0 || index >= static_cast<int>(abilities_.size())) return false;
  IAbility& ability = *abilities_[index];
  if (!ability.canUse(*this, field, robots, targetX, targetY)) return false;
  if (!tryUseAbility()) return false;
  if (!spendEnergy(ability.getEnergyCost())) return false;
  ability.use(*this, field, robots, targetX, targetY);
  return true;
}

bool Robot::isAlive() const { return healthPoints_ > 0; }
bool Robot::isEnemy() const { return isEnemy_; }

int Robot::takePendingRankUps() {
  const int pending = pendingRankUps_;
  pendingRankUps_ = 0;
  return pending;
}

bool Robot::hasAbility(const std::string& name) const {
  for (const auto& ability : abilities_) {
    if (ability->getName() == name) {
      return true;
    }
  }
  return false;
}

// === Статусы (ЛР №2): делегирование в StatusProcessor ===
void Robot::addStatus(std::unique_ptr<IStatus> status) {
  if (!status) return;
  for (auto& s : statuses_) {
    if (s->getName() == status->getName()) {
      s->stackWith(*status);
      return;
    }
  }
  statuses_.push_back(std::move(status));
}

void Robot::processTurnStart() {
  StatusProcessor::processTurnStart(*this, statuses_);
}

void Robot::processTurnEnd() {
  StatusProcessor::processTurnEnd(*this, statuses_);
}

bool Robot::tryUseAbility() {
  return !StatusProcessor::checkAbilityBlock(*this, statuses_);
}

void Robot::applyDamage(int& damage) {
  StatusProcessor::applyDamage(damage, statuses_);
}

bool Robot::canMove() const {
  for (const auto& s : statuses_) {
    if (s->getName() == "Slow") return false;
  }
  return true;
}

const std::vector<std::unique_ptr<IStatus>>& Robot::statuses() const {
  return statuses_;
}

void Robot::clearStatuses() { statuses_.clear(); }

int Robot::getPendingRankUps() const { return pendingRankUps_; }

void Robot::setPendingRankUps(int pending) {
  pendingRankUps_ = pending < 0 ? 0 : pending;
}

void Robot::setLogger(ILogger* logger) { logger_ = logger; }
ILogger* Robot::logger() const { return logger_; }

void Robot::emitGameInfo(const std::string& message) const {
  if (logger_ != nullptr) {
    logger_->logGameInfo(message);
  }
}