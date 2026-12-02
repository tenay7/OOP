#ifndef INPUT_HANDLER_HPP
#define INPUT_HANDLER_HPP

#include <deque>
#include <string>
#include <unordered_map>

#include "GameCommand.hpp"
#include "TextUtil.hpp"

// InputHandler — система ввода команд (слой UI).
// Читает нажатие пользователя и преобразует его в GameCommand.
// Привязка клавиш задаётся файлом конфигурации; при некорректном файле
// управление откатывается к умолчанию с оповещением (ЛР3 п.2).
// Не зависит от Renderer и не знает об игровых сущностях.
class InputHandler {
 public:
  explicit InputHandler(const std::string& configPath);

  // Читает строку ввода и возвращает команду (Unknown, если клавиша не
  // назначена).
  GameCommand readCommand();
  void clearPendingCommands();

  // Клавиша, назначенная команде (для подсказок контроллеру).
  std::string keyFor(GameCommand command) const;

  int readNumber();
  bool readPair(int& first, int& second);
  void waitForEnter();

 private:
  struct CommandInfo {
    GameCommand command;
    const char* name;
    const char* defaultKey;
    const char* description;
  };

  void loadConfig(const std::string& configPath);
  void applyDefaults();
  void fallbackToDefaults(const std::string& reason);
  static const CommandInfo* findCommandInfo(const std::string& name);

  std::unordered_map<std::string, GameCommand> keyToCommand_;
  std::deque<GameCommand> pending_;
  static const CommandInfo kCommandInfos[];
  static const int kCommandCount;
};

#endif  // INPUT_HANDLER_HPP