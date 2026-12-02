#ifndef STATUS_PROCESSOR_H
#define STATUS_PROCESSOR_H

#include <memory>
#include <string>
#include <vector>

class Robot;
class IStatus;

// StatusProcessor — класс-помощник (Pure Fabrication, GRASP).
// Отвечает за обработку статусов, разгружая класс Robot.

class StatusProcessor {
 public:
  static void processTurnStart(Robot& robot,
                               std::vector<std::unique_ptr<IStatus>>& statuses);
  static void processTurnEnd(Robot& robot,
                             std::vector<std::unique_ptr<IStatus>>& statuses);
  static void applyDamage(int& damage,
                          std::vector<std::unique_ptr<IStatus>>& statuses);
  static bool checkAbilityBlock(
      const Robot& owner, std::vector<std::unique_ptr<IStatus>>& statuses);

 private:
  static void removeExpired(std::vector<std::unique_ptr<IStatus>>& statuses);
};

#endif  // STATUS_PROCESSOR_H