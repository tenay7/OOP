#ifndef ILOGGER_HPP
#define ILOGGER_HPP

#include <string>

// уровни логирования ( доп. 3)
enum class LogLevel {
  ProgramInfo,   // информация о программе
  GameInfo,      // информация об игре
  ProgramError,  // ошибки программы
  GameError      // ошибки в игре
};

// ILogger — интерфейс логирования. Куда писать (файл/консоль) решает
// реализация.
class ILogger {
 public:
  virtual ~ILogger() = default;

  virtual void log(LogLevel level, const std::string& message) = 0;

  void logProgramInfo(const std::string& message) {
    log(LogLevel::ProgramInfo, message);
  }
  void logGameInfo(const std::string& message) {
    log(LogLevel::GameInfo, message);
  }
  void logProgramError(const std::string& message) {
    log(LogLevel::ProgramError, message);
  }
  void logGameError(const std::string& message) {
    log(LogLevel::GameError, message);
  }
};

#endif  // ILOGGER_HPP