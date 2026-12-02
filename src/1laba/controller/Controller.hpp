#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <type_traits>
#include <vector>

#include "FileRenderScheme.hpp"
#include "GameBase.hpp"
#include "GameCommand.hpp"
#include "InputHandler.hpp"
#include "Renderer.hpp"
#include "SaveManager.hpp"
#include "StandardRenderScheme.hpp"

// GameController — контроллер игрового цикла (GRASP Controller).
// Координирует ввод игрока, ходы ИИ, работу заводов, регенерацию
// и проверку условий завершения уровня.
// Игровых правил внутри нет — только вызовы методов моделей.
// Зависит от абстракции GameBase: не знает о Game<T> и генераторе (DIP).
class GameController {
 public:
  GameController(GameBase& game, InputHandler& input);

  void run();

 private:
  void processPlayerTurn();
  void processAITurn();

  bool tryPlayerMove(Robot& player, int dx, int dy, int& remainingMoves);

  // Декомпозиция ИИ (SRP)
  void tryUseAIAbility(Robot& robot, const Robot& player);
  void moveAITowardsPlayer(Robot& robot, const Robot& player);
  bool findTeleportTarget(const Robot& robot, const Robot& player, int& outX,
                          int& outY);

  void updateFactories();
  void endOfTurnRegeneration();
  void checkWinCondition();
  void renderCurrentState();
  void printLevelHeader();
  void printGameOver();

  void chooseStartingAbility();
  bool handleAbilityCommand(Robot& player);
  void handleRankUpChoices(Robot& player);
  void learnNewAbility(Robot& player, const std::vector<int>& learnable);
  void upgradeExistingAbility(Robot& player);

  bool commandMove(GameCommand command, int& dx, int& dy) const;
  std::string buildControlsHint() const;

  GameBase& game_;
  InputHandler& input_;
  Renderer<std::conditional_t<config::kUseFileRenderScheme, FileRenderScheme,
                              StandardRenderScheme>>
      renderer_;

  void handleSaveCommand();
  void handleLoadCommand();

  SaveManager saveManager_;
  bool restartTurnAfterLoad_ = false;

  void logInfo(const std::string& message) const;
  void logError(const std::string& message) const;

  int abilitiesUsedThisTurn_ = 0;
};

#endif  // CONTROLLER_HPP