#ifndef STATUS_FACTORY_H
#define STATUS_FACTORY_H

#include <memory>
#include <string>
#include "IStatus.hpp"

// StatusFactory — единственная точка создания статусов.
class StatusFactory {
 public:
  static int statusesCount();  
  static std::unique_ptr<IStatus> createByIndex(int index);
  static std::unique_ptr<IStatus> createByIndex(int index, int stateValue);
  static int indexByName(const std::string& name);
  static std::unique_ptr<IStatus> createRandom();
};

#endif  // STATUS_FACTORY_H