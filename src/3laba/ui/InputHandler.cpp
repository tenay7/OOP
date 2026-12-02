#include "InputHandler.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_set>

#include "TextUtil.hpp"

// Единая таблица команд: имя в конфиге, клавиша по умолчанию, описание.
const InputHandler::CommandInfo InputHandler::kCommandInfos[] = {
    {GameCommand::MoveUp, "move_up", "w", "Move up"},
    {GameCommand::MoveDown, "move_down", "s", "Move down"},
    {GameCommand::MoveLeft, "move_left", "a", "Move left"},
    {GameCommand::MoveRight, "move_right", "d", "Move right"},
    {GameCommand::UseAbility, "use_ability", "c", "Use ability"},
    {GameCommand::ToggleView, "toggle_view", "v", "Toggle view mode"},
    {GameCommand::EndTurn, "end_turn", "e", "End turn"},
    {GameCommand::SaveGame, "save_game", "k", "Save game"},
    {GameCommand::LoadGame, "load_game", "l", "Load game"},
    {GameCommand::ExitToMenu, "exit_to_menu", "q", "Exit to menu"},
};

const int InputHandler::kCommandCount =
    static_cast<int>(sizeof(kCommandInfos) / sizeof(kCommandInfos[0]));

InputHandler::InputHandler(const std::string& configPath) {
  applyDefaults();
  loadConfig(configPath);
}

void InputHandler::applyDefaults() {
  keyToCommand_.clear();
  for (int i = 0; i < kCommandCount; ++i) {
    keyToCommand_[TextUtil::toLower(kCommandInfos[i].defaultKey)] =
        kCommandInfos[i].command;
  }
}

const InputHandler::CommandInfo* InputHandler::findCommandInfo(
    const std::string& name) {
  for (int i = 0; i < kCommandCount; ++i) {
    if (name == kCommandInfos[i].name) {
      return &kCommandInfos[i];
    }
  }
  return nullptr;
}

void InputHandler::loadConfig(const std::string& configPath) {
  std::ifstream file(configPath);
  if (!file.is_open()) {
    fallbackToDefaults("cannot open '" + configPath + "'");
    return;
  }

  std::unordered_map<std::string, GameCommand> parsed;
  std::unordered_set<std::string> usedKeys;
  std::unordered_set<std::string> seenCommands;

  std::string line;
  int lineNumber = 0;
  while (std::getline(file, line)) {
    ++lineNumber;
    const std::string trimmed = TextUtil::trim(line);
    if (trimmed.empty() || trimmed[0] == '#') {
      continue;
    }

    const auto separator = trimmed.find('=');
    if (separator == std::string::npos) {
      fallbackToDefaults("line " + std::to_string(lineNumber) +
                         ": expected 'command = key'");
      return;
    }

    const std::string commandName = TextUtil::toLower(TextUtil::trim(trimmed.substr(0, separator)));
    const std::string key = TextUtil::toLower(TextUtil::trim(trimmed.substr(separator + 1)));

    const CommandInfo* info = findCommandInfo(commandName);
    if (info == nullptr) {
      fallbackToDefaults("line " + std::to_string(lineNumber) +
                         ": unknown command '" + commandName + "'");
      return;
    }
    if (key.empty()) {
      fallbackToDefaults("line " + std::to_string(lineNumber) +
                         ": empty key for '" + commandName + "'");
      return;
    }
    // Одна команда — одна клавиша (повторное назначение запрещены).
    if (!seenCommands.insert(commandName).second) {
      fallbackToDefaults("line " + std::to_string(lineNumber) + ": command '" +
                         commandName + "' assigned twice");
      return;
    }
    // Одна клавиша — одна команда (конфликт запрещён).
    if (!usedKeys.insert(key).second) {
      fallbackToDefaults("line " + std::to_string(lineNumber) + ": key '" +
                         key + "' assigned to several commands");
      return;
    }
    parsed[key] = info->command;
  }

  // Назначены ли все команды.
  if (seenCommands.size() != static_cast<std::size_t>(kCommandCount)) {
    fallbackToDefaults("not all commands are assigned a key");
    return;
  }

  keyToCommand_ = std::move(parsed);
}

void InputHandler::fallbackToDefaults(const std::string& reason) {
  applyDefaults();
  std::cout << "[Input] Invalid controls config (" << reason
            << "). Default controls applied.\n";
}

GameCommand InputHandler::readCommand() {
  // Сначала отдаём команды, накопленные из предыдущей строки.
  if (!pending_.empty()) {
    const GameCommand command = pending_.front();
    pending_.pop_front();
    return command;
  }

  std::string line;
  if (!std::getline(std::cin, line)) {
    return GameCommand::Unknown;
  }
  const std::string key = TextUtil::toLower(TextUtil::trim(line));

  // Строка целиком совпала с назначенной клавишей (в т.ч. многосимвольной).
  const auto whole = keyToCommand_.find(key);
  if (whole != keyToCommand_.end()) {
    return whole->second;
  }

  // Иначе трактуем строку как последовательность односимвольных клавиш.
  for (char symbol : key) {
    const auto it = keyToCommand_.find(std::string(1, symbol));
    if (it != keyToCommand_.end()) {
      pending_.push_back(it->second);
    }
  }
  if (pending_.empty()) {
    return GameCommand::Unknown;
  }
  const GameCommand command = pending_.front();
  pending_.pop_front();
  return command;
}

void InputHandler::clearPendingCommands() { pending_.clear(); }

std::string InputHandler::keyFor(GameCommand command) const {
  for (const auto& binding : keyToCommand_) {
    if (binding.second == command) {
      return binding.first;
    }
  }
  return "?";
}

int InputHandler::readNumber() {
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream stream(line);
    int value = 0;
    if (stream >> value) {
      return value;
    }
    std::cout << "Please enter a number: ";
  }
  return 0;
}

bool InputHandler::readPair(int& first, int& second) {
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream stream(line);
    if (stream >> first >> second) {
      return true;
    }
    std::cout << "Enter two numbers (x y): ";
  }
  return false;
}

void InputHandler::waitForEnter() {
  std::string line;
  std::getline(std::cin, line);
}