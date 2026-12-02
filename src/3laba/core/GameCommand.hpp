#ifndef GAME_COMMAND_HPP
#define GAME_COMMAND_HPP

// Игровая команда — результат работы системы ввода.
// Контроллер получает команду, а не символ клавиши: привязка клавиш
// изолирована в InputHandler (требование ЛР3 п.2).
enum class GameCommand {
  MoveUp,
  MoveDown,
  MoveLeft,
  MoveRight,
  UseAbility,
  ToggleView,
  EndTurn,
  SaveGame,
  LoadGame,
  ExitToMenu,
  Unknown
};

#endif  // GAME_COMMAND_HPP