#include "StatusProcessor.hpp"

#include <algorithm>

#include "IStatus.hpp"
#include "Robot.hpp"

void StatusProcessor::removeExpired(
    std::vector<std::unique_ptr<IStatus>>& statuses) {
  statuses.erase(std::remove_if(statuses.begin(), statuses.end(),
                                [](const std::unique_ptr<IStatus>& s) {
                                  return s->isExpired();
                                }),
                 statuses.end());
}

void StatusProcessor::processTurnStart(
    Robot& robot, std::vector<std::unique_ptr<IStatus>>& statuses) {
  for (auto& status : statuses) {
    status->onTurnStart(robot);
    if (!robot.isAlive()) break;
  }
  removeExpired(statuses);
}

void StatusProcessor::processTurnEnd(
    Robot& robot, std::vector<std::unique_ptr<IStatus>>& statuses) {
  for (auto& status : statuses) {
    status->onTurnEnd(robot);
    if (!robot.isAlive()) break;
  }
  removeExpired(statuses);
}

void StatusProcessor::applyDamage(
    int& damage, std::vector<std::unique_ptr<IStatus>>& statuses) {
  for (auto& status : statuses) {
    status->onDamage(damage);
  }
  removeExpired(statuses);
}

bool StatusProcessor::checkAbilityBlock(
    const Robot& owner, std::vector<std::unique_ptr<IStatus>>& statuses) {
  for (auto it = statuses.begin(); it != statuses.end(); ++it) {
    if ((*it)->onAbilityUse()) {
      owner.emitGameInfo(owner.getName() + ": ability blocked by " +
                         (*it)->getName() + "!");
      statuses.erase(it);
      return true;
    }
  }
  return false;
}