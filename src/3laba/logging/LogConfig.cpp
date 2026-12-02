#include "LogConfig.hpp"

#include <fstream>
#include <iostream>

#include "TextUtil.hpp"

LogSettings LogConfig::defaults() const { return LogSettings{}; }

LogSettings LogConfig::fallback(const std::string& path, int line,
                                const std::string& reason) const {
  std::cout << "[Log] Invalid logging config " << path << ":" << line << " ("
            << reason << "). Default logging applied.\n";
  return defaults();
}

bool LogConfig::applyLevelLine(const std::string& value,
                               LogSettings& out) const {
  if (value == "all") {
    out.programInfo = out.gameInfo = out.programError = out.gameError = true;
    return true;
  }
  if (value == "none") {
    out.programInfo = out.gameInfo = out.programError = out.gameError = false;
    return true;
  }
  if (value == "program_info") return out.programInfo = true, true;
  if (value == "game_info") return out.gameInfo = true, true;
  if (value == "program_error") return out.programError = true, true;
  if (value == "game_error") return out.gameError = true, true;
  return false;
}

LogSettings LogConfig::load(const std::string& path) const {
  std::ifstream file(path);
  if (!file.is_open()) {
    return fallback(path, 0, "cannot open file");
  }

  LogSettings parsed{};  // старт: всё выключено, комбинация набирается строками
  parsed.mirrorToConsole = true;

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
      return fallback(path, lineNumber, "expected 'key = value'");
    }
    const std::string key = TextUtil::trim(trimmed.substr(0, separator));
    const std::string value = TextUtil::trim(trimmed.substr(separator + 1));

    if (key == "level") {
      if (!applyLevelLine(value, parsed)) {
        return fallback(path, lineNumber, "unknown level '" + value + "'");
      }
    } else if (key == "console") {
      if (value == "on") {
        parsed.mirrorToConsole = true;
      } else if (value == "off") {
        parsed.mirrorToConsole = false;
      } else {
        return fallback(path, lineNumber, "console must be on/off");
      }
    } else {
      return fallback(path, lineNumber, "unknown key '" + key + "'");
    }
  }
  return parsed;
}