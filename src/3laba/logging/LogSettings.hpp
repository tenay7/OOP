#ifndef LOG_SETTINGS_HPP
#define LOG_SETTINGS_HPP

// LogSettings — выбранная пользователем комбинация уровней логирования.
struct LogSettings {
  bool programInfo = true;
  bool gameInfo = true;
  bool programError = true;
  bool gameError = true;

  bool mirrorToConsole = true;  // обратная связь
};

#endif  // LOG_SETTINGS_HPP