#ifndef CONSOLE_SUPPORT_HPP
#define CONSOLE_SUPPORT_HPP

// ConsoleSupport — платформенные операции консоли (ANSI-цвета, очистка экрана).
// Вынесены из шаблонного Renderer.hpp, чтобы <windows.h> не попадал в каждый
// translation unit: его макросы min/max ломали std::min в генераторах.
// static оправдан: утилита без состояния, зависит только от платформы.
class ConsoleSupport {
 public:
  static void enableAnsiColors();
  static void clearScreen();
};

#endif  // CONSOLE_SUPPORT_HPP