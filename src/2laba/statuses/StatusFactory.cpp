#include "StatusFactory.hpp"

#include <random>

#include "Burn.hpp"
#include "GameConstants.hpp"
#include "Overload.hpp"
#include "Shield.hpp"
#include "Slow.hpp"

int StatusFactory::statusesCount() { return config::kStatusCount; }

std::unique_ptr<IStatus> StatusFactory::createByIndex(int index) {
  switch (index) {
    case config::kStatusSlow:     return std::make_unique<Slow>();
    case config::kStatusOverload: return std::make_unique<Overload>();
    case config::kStatusBurn:     return std::make_unique<Burn>();
    case config::kStatusShield:   return std::make_unique<Shield>();
    default: return nullptr;
  }
}

std::unique_ptr<IStatus> StatusFactory::createRandom() {
  static std::mt19937 generator(std::random_device{}());
  std::uniform_int_distribution<int> distribution(0, statusesCount() - 1);
  return createByIndex(distribution(generator));
}

std::unique_ptr<IStatus> StatusFactory::createByIndex(int index,
                                                      int stateValue) {
  switch (index) {
    case config::kStatusSlow:
      return std::make_unique<Slow>(stateValue);
    case config::kStatusOverload:
      return std::make_unique<Overload>(stateValue != 0);
    case config::kStatusBurn:
      return std::make_unique<Burn>(stateValue);
    case config::kStatusShield:
      return std::make_unique<Shield>(stateValue);
    default:
      return nullptr;
  }
}

int StatusFactory::indexByName(const std::string& name) {
  for (int i = 0; i < statusesCount(); ++i) {
    if (createByIndex(i)->getName() == name) {
      return i;
    }
  }
  return -1;
}