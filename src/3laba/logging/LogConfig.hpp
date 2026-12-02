#ifndef LOG_CONFIG_HPP
#define LOG_CONFIG_HPP

#include <string>

#include "LogSettings.hpp"

// LogConfig — читает настройки логирования из config/logging.cfg.
// Формат: строки "level = <имя>" (program_info, game_info, program_error,
// game_error, all, none; каждая строка включает один уровень) и "console =
// on/off". Пустой файл = логирование выключено (валидная комбинация).
// Некорректная строка = откат к умолчанию (все уровни) с оповещением.
class LogConfig {
 public:
  LogSettings load(const std::string& path) const;

 private:
  bool applyLevelLine(const std::string& value, LogSettings& out) const;
  LogSettings defaults() const;
  LogSettings fallback(const std::string& path, int line,
                       const std::string& reason) const;
};

#endif  // LOG_CONFIG_HPP