#ifndef GAME_LOGGER_HPP
#define GAME_LOGGER_HPP

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "GameConstants.hpp"
#include "ILogger.hpp"
#include "LogSettings.hpp"

// GameLogger — реализация логирования в файл (ЛР3, доп. 3).
// Параметр шаблона SplitFiles: false — все логи в один файл,
// true — информация и ошибки в разные файлы.
template <bool SplitFiles>
class GameLogger : public ILogger {
 public:
  explicit GameLogger(const LogSettings& settings) : settings_(settings) {
    std::filesystem::create_directories(config::kLogDir);
    if (SplitFiles) {
      infoStream_.open(config::kLogInfoFile);
      errorStream_.open(config::kLogErrorFile);
    } else {
      infoStream_.open(config::kLogSingleFile);
    }
  }

  void log(LogLevel level, const std::string& message) override {
    if (enabled(level)) {
      std::ofstream& stream = streamFor(level);
      if (stream.is_open()) {
        stream << timestamp() << " [" << tag(level) << "] " << message << "\n";
      }
    }
    if (settings_.mirrorToConsole && level == LogLevel::GameInfo) {
      std::cout << message << "\n";
    }
  }

 private:
  bool enabled(LogLevel level) const {
    switch (level) {
      case LogLevel::ProgramInfo:
        return settings_.programInfo;
      case LogLevel::GameInfo:
        return settings_.gameInfo;
      case LogLevel::ProgramError:
        return settings_.programError;
      case LogLevel::GameError:
        return settings_.gameError;
    }
    return false;
  }

  std::ofstream& streamFor(LogLevel level) {
    if (!SplitFiles) {
      return infoStream_;
    }
    const bool isError =
        (level == LogLevel::ProgramError) || (level == LogLevel::GameError);
    return isError ? errorStream_ : infoStream_;
  }

  static std::string tag(LogLevel level) {
    switch (level) {
      case LogLevel::ProgramInfo:
        return "PROGRAM_INFO";
      case LogLevel::GameInfo:
        return "GAME_INFO";
      case LogLevel::ProgramError:
        return "PROGRAM_ERROR";
      case LogLevel::GameError:
        return "GAME_ERROR";
    }
    return "UNKNOWN";
  }

  static std::string timestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S",
                  std::localtime(&time));
    return buffer;
  }

  LogSettings settings_;
  std::ofstream infoStream_;
  std::ofstream errorStream_;
};

#endif  // GAME_LOGGER_HPP