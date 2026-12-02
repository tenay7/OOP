#include "Controller.hpp"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <utility>
#include <vector>

#include "AbilityFactory.hpp"
#include "ILogger.hpp"
#include "StatusFactory.hpp"

using GameResult = GameBase::GameResult;

GameController::GameController(GameBase& game, InputHandler& input)
    : game_(game), input_(input) {}

void GameController::run() {
  chooseStartingAbility();

  while (game_.result() == GameResult::Playing ||
         game_.result() == GameResult::NextLevel) {
    if (game_.result() == GameResult::NextLevel) {
      if (!game_.nextLevel()) {
        game_.setResult(GameResult::Won);
        break;
      }
    }

    processPlayerTurn();
    if (game_.result() != GameResult::Playing) {
      break;
    }

    if (restartTurnAfterLoad_) {
      restartTurnAfterLoad_ = false;
      continue;  // пропускаем ход ИИ - игрок получает ход с заг сост
    }

    processAITurn();
    updateFactories();
    endOfTurnRegeneration();
    checkWinCondition();

    if (game_.result() == GameResult::NextLevel) {
      std::cout << "\nLevel cleared!\n";
    }
    if (game_.result() == GameResult::Playing) {
      std::cout << "\nPress Enter to continue...";
      input_.waitForEnter();
    }
  }

  renderCurrentState();
  printGameOver();
}

void GameController::processPlayerTurn() {
  Robot* player = game_.findPlayer();
  if (player == nullptr || !player->isAlive()) {
    return;
  }
  input_.clearPendingCommands();
  abilitiesUsedThisTurn_ = 0;

  player->processTurnStart();
  if (!player->isAlive()) {
    game_.setResult(GameResult::Lost);
    return;
  }

  // Модификатор 1.b: каждый ход игроку прилетает случайный статус.
  if (game_.difficulty().randomStatusEachTurn) {
    player->addStatus(StatusFactory::createRandom());
    logInfo(player->getName() +
            " receives a random status (difficulty modifier).");
  }

  int remainingMoves = player->getSpeed();
  renderCurrentState();
  std::cout << "\nYour turn (speed: " << remainingMoves << " moves)\n";
  if (!player->canMove()) {
    std::cout << player->getName()
              << " is Slowed: movement blocked, abilities still available.\n";
  }

  while (remainingMoves > 0) {
    std::cout << "Moves left: " << remainingMoves << "\n";
    std::cout << buildControlsHint() << "\n> ";
    const GameCommand command = input_.readCommand();

    if (command == GameCommand::ExitToMenu) {
      std::cout << "Returning to main menu...\n";
      game_.setResult(GameResult::ToMenu);
      return;
    }

    if (command == GameCommand::EndTurn) {
      break;
    }
    if (command == GameCommand::ToggleView) {
      renderer_.toggleMode();
      renderCurrentState();
      continue;
    }
    if (command == GameCommand::UseAbility) {
      if (handleAbilityCommand(*player)) {
        renderCurrentState();
      }
      continue;
    }

    if (command == GameCommand::SaveGame) {
      handleSaveCommand();
      continue;
    }
    if (command == GameCommand::LoadGame) {
      handleLoadCommand();
      continue;
    }

    int dx = 0;
    int dy = 0;
    if (commandMove(command, dx, dy)) {
      if (!tryPlayerMove(*player, dx, dy, remainingMoves)) {
        break;
      }
      continue;
    }
    std::cout << "Unknown command.\n";
  }

  handleRankUpChoices(*player);
  player->processTurnEnd();
  std::cout << "Turn ended.\n";
}

bool GameController::tryPlayerMove(Robot& player, int dx, int dy,
                                   int& remainingMoves) {
  if (!player.canMove()) {
    std::cout << player.getName()
              << " is Slowed and cannot move! (E to end turn)\n";
    logError(player.getName() + ": move attempt while Slowed");
    return true;
  }

  const int newX = player.getX() + dx;
  const int newY = player.getY() + dy;
  if (!game_.field().isWithinField(newX, newY)) {
    std::cout << "Cannot move there.\n";
    logError(player.getName() + ": attempt to move outside field (" +
             std::to_string(newX) + ", " + std::to_string(newY) + ")");
    return true;
  }

  const int moveCost = game_.field().getCell(newX, newY).getMovementCost();
  if (moveCost > remainingMoves) {
    std::cout << "Not enough speed! Need " << moveCost << ", you have "
              << remainingMoves << "\n";
    logError(player.getName() + ": not enough speed for cell (" +
             std::to_string(newX) + ", " + std::to_string(newY) + ")");
    return true;
  }

  const bool cellHadStatus = game_.field().getCell(newX, newY).hasStatuses();
  const auto result =
      game_.field().tryMoveRobot(player, newX, newY, game_.getRobotPointers());

  if (result == GameField::MoveResult::Moved) {
    remainingMoves -= moveCost;
    logInfo(player.getName() + " moved to (" + std::to_string(newX) + ", " +
            std::to_string(newY) + "). Cost: " + std::to_string(moveCost));
    if (cellHadStatus) {
      logInfo(player.getName() + " stepped on a status cell!");
    }
    renderCurrentState();
    return true;
  }
  if (result == GameField::MoveResult::Interaction) {
    logInfo(player.getName() + ": interaction occurred.");
    renderCurrentState();
    return false;
  }

  // Сюда попадаем при непроходимой клетке: GameField уже залогировал
  // GameError сам, здесь только подсказка игроку.
  std::cout << "Cannot move there.\n";
  return true;
}

void GameController::processAITurn() {
  Robot* player = game_.findPlayer();
  if (player == nullptr || !player->isAlive()) {
    return;
  }

  std::cout << "\n--- Enemy Turn ---\n";

  // Список роботов не меняется во время хода ИИ
  const auto robots = game_.getRobotPointers();
  for (Robot* robotPtr : robots) {
    if (robotPtr == nullptr) {
      continue;
    }
    Robot& robot = *robotPtr;
    if (!robot.isEnemy() || !robot.isAlive()) {
      continue;
    }

    robot.processTurnStart();
    if (!robot.isAlive()) {
      continue;
    }
    if (!player->isAlive()) {
      break;
    }

    tryUseAIAbility(robot, *player);
    moveAITowardsPlayer(robot, *player);

    robot.processTurnEnd();
  }

  std::cout << "--- Enemy Turn End ---\n";
}

void GameController::tryUseAIAbility(Robot& robot, const Robot& player) {
  if (robot.abilities().empty() || robot.getCurrentEnergy() <= 0) {
    return;
  }

  const auto robots = game_.getRobotPointers();
  const int distance = std::abs(player.getX() - robot.getX()) +
                       std::abs(player.getY() - robot.getY());

  for (std::size_t i = 0; i < robot.abilities().size(); ++i) {
    const auto& ability = robot.abilities()[i];
    const int index = static_cast<int>(i);

    if (ability->getName() == "Heal" &&
        robot.getHealthPoints() < robot.getMaxHealthPoints() / 2) {
      robot.useAbility(index, game_.field(), robots, 0, 0);
      return;
    }

    if (ability->getName() == "Teleport" &&
        distance > config::kTeleportRadius) {
      int targetX = 0;
      int targetY = 0;
      if (findTeleportTarget(robot, player, targetX, targetY)) {
        robot.useAbility(index, game_.field(), robots, targetX, targetY);
      }
      return;
    }
  }
}

bool GameController::findTeleportTarget(const Robot& robot, const Robot& player,
                                        int& outX, int& outY) {
  const auto robots = game_.getRobotPointers();
  const int currentDistance = std::abs(player.getX() - robot.getX()) +
                              std::abs(player.getY() - robot.getY());

  int bestX = -1;
  int bestY = -1;
  int bestDistance = currentDistance;

  for (int dx = -config::kTeleportRadius; dx <= config::kTeleportRadius; ++dx) {
    for (int dy = -config::kTeleportRadius; dy <= config::kTeleportRadius;
         ++dy) {
      if (std::abs(dx) + std::abs(dy) > config::kTeleportRadius) continue;
      if (dx == 0 && dy == 0) continue;

      const int x = robot.getX() + dx;
      const int y = robot.getY() + dy;
      if (!game_.field().isWithinField(x, y)) continue;
      if (!game_.field().getCell(x, y).isPassable()) continue;
      if (game_.field().isCellOccupied(x, y, robots, &robot)) continue;

      const int distance =
          std::abs(player.getX() - x) + std::abs(player.getY() - y);
      if (distance < bestDistance) {
        bestDistance = distance;
        bestX = x;
        bestY = y;
      }
    }
  }

  if (bestX == -1) {
    return false;
  }
  outX = bestX;
  outY = bestY;
  return true;
}

void GameController::moveAITowardsPlayer(Robot& robot, const Robot& player) {
  // Замедление запрещает передвижение любому роботу
  if (!robot.canMove()) {
    std::cout << robot.getName() << " is Slowed and cannot move!\n";
    return;
  }

  const int currentX = robot.getX();
  const int currentY = robot.getY();
  const int distance =
      std::abs(player.getX() - currentX) + std::abs(player.getY() - currentY);
  const auto robots = game_.getRobotPointers();

  if (distance == 1) {
    game_.field().tryMoveRobot(robot, player.getX(), player.getY(), robots);
    return;
  }

  struct Move {
    int dx;
    int dy;
  };
  const Move moves[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

  int bestMove = -1;
  int bestDistance = distance;
  for (int i = 0; i < 4; ++i) {
    const int newX = currentX + moves[i].dx;
    const int newY = currentY + moves[i].dy;

    if (!game_.field().isWithinField(newX, newY) ||
        !game_.field().getCell(newX, newY).isPassable()) {
      continue;
    }
    if (game_.field().isCellOccupied(newX, newY, robots, &robot)) continue;

    const int newDistance =
        std::abs(player.getX() - newX) + std::abs(player.getY() - newY);
    if (newDistance < bestDistance) {
      bestDistance = newDistance;
      bestMove = i;
    }
  }

  if (bestMove == -1) {
    std::cout << robot.getName() << " cannot move closer.\n";
    return;
  }

  const int newX = currentX + moves[bestMove].dx;
  const int newY = currentY + moves[bestMove].dy;
  const bool cellHadStatus = game_.field().getCell(newX, newY).hasStatuses();

  const auto result = game_.field().tryMoveRobot(robot, newX, newY, robots);
  if (result == GameField::MoveResult::Moved) {
    logInfo(robot.getName() + " moves to (" + std::to_string(newX) + ", " +
            std::to_string(newY) + ")");
    if (cellHadStatus) {
      logInfo(robot.getName() + " stepped on a status cell!");
    }
  }
}

void GameController::updateFactories() {
  for (auto& factory : game_.factories()) {
    auto enemy = factory.update(game_.field(), game_.getRobotPointers());
    if (enemy) {
      logInfo("A new enemy emerges from the factory!");
      game_.addRobot(std::move(enemy));
    }
  }
}

void GameController::endOfTurnRegeneration() {
  for (Robot* robot : game_.getRobotPointers()) {
    if (robot != nullptr && robot->isAlive()) {
      robot->recoverEnergy(config::kEnergyRegenPerTurn);
    }
  }
}

void GameController::checkWinCondition() {
  Robot* player = game_.findPlayer();
  if (player == nullptr || !player->isAlive()) {
    game_.setResult(GameResult::Lost);
    return;
  }

  for (const Robot* robot : game_.getRobotPointers()) {
    if (robot != nullptr && robot->isEnemy() && robot->isAlive()) {
      return;
    }
  }
  for (const auto& factory : game_.factories()) {
    if (!factory.isExhausted()) {
      return;  // завод ещё выпустит врагов — уровень не пройден
    }
  }
  game_.setResult(GameResult::NextLevel);  // не Won: уровни сменяются
}

void GameController::renderCurrentState() {
  Robot* player = game_.findPlayer();
  if (player != nullptr && player->isAlive()) {
    game_.field().updateVisibility(*player);
  }
  renderer_.render(game_.field(), game_.getRobotPointers(), game_.factories());
  printLevelHeader();
}

void GameController::printLevelHeader() {
  const auto total = game_.totalLevels();
  std::cout << "\n=== Level " << game_.currentLevel();
  if (total.has_value()) {
    std::cout << " / " << total.value();
  } else {
    std::cout << " (endless)";
  }
  std::cout << " ===\n";
}

void GameController::printGameOver() {
  std::cout << "\nGame Over! ";
  switch (game_.result()) {
    case GameResult::Won:
      std::cout << "You Win!\n";
      break;
    case GameResult::Lost:
      std::cout << "You Lose!\n";
      break;
    case GameResult::Aborted:
      std::cout << "Game aborted.\n";
      break;
    case GameResult::Playing:
    case GameResult::NextLevel:
      break;
    case GameResult::ToMenu:
      std::cout << "Returned to main menu.\n";
      break;
  }
}

void GameController::chooseStartingAbility() {
  Robot* player = game_.findPlayer();
  // Выбор offered только в новой партии: после загрузки сохранения
  // или перехода между уровнями способности уже есть.
  if (player == nullptr || !player->abilities().empty()) {
    return;
  }

  std::cout << "\nChoose your starting ability:\n";
  for (int i = 0; i < AbilityFactory::abilitiesCount(); ++i) {
    const auto ability = AbilityFactory::createByIndex(i);
    std::cout << i + 1 << ". " << ability->describe() << "\n";
  }

  std::cout << "Ability number: ";
  int choice = input_.readNumber();
  if (choice < 1 || choice > AbilityFactory::abilitiesCount()) {
    std::cout << "Invalid choice, Melee Strike assigned by default.\n";
    choice = 1;
  }
  player->addAbility(AbilityFactory::createByIndex(choice - 1));
  std::cout << "You received: " << player->abilities().back()->getName()
            << "\n";
}

bool GameController::handleAbilityCommand(Robot& player) {
  if (player.abilities().empty()) {
    std::cout << "You have no abilities yet.\n";
    return false;
  }

  if (game_.difficulty().oneAbilityPerTurn && abilitiesUsedThisTurn_ >= 1) {
    std::cout << "Modifier: only one ability per turn.\n";
    logError(player.getName() +
             ": ability blocked by one-ability-per-turn modifier");
    return false;
  }

  std::cout << "\nYour abilities (energy: " << player.getCurrentEnergy()
            << "):\n";
  for (std::size_t i = 0; i < player.abilities().size(); ++i) {
    std::cout << i + 1 << ". " << player.abilities()[i]->describe() << "\n";
  }

  std::cout << "Ability number (0 to cancel): ";
  const int choice = input_.readNumber();
  if (choice < 1 || choice > static_cast<int>(player.abilities().size())) {
    return false;
  }
  const int index = choice - 1;

  int targetX = 0;
  int targetY = 0;
  if (player.abilities()[index]->requiresTarget()) {
    std::cout << "Target coordinates (x y): ";
    if (!input_.readPair(targetX, targetY)) {
      return false;
    }
  }

  if (!player.useAbility(index, game_.field(), game_.getRobotPointers(),
                         targetX, targetY)) {
    std::cout << "Cannot use ability (blocked by status, not enough energy, "
                 "or invalid target).\n";
    std::cout << "Press Enter to continue...";
    input_.waitForEnter();
    return false;
  }
  ++abilitiesUsedThisTurn_;
  return true;
}

void GameController::handleRankUpChoices(Robot& player) {
  const int pending = player.takePendingRankUps();
  for (int i = 0; i < pending; ++i) {
    std::cout << "\n=== Rank up! Current rank: " << player.getRank()
              << " ===\n";

    std::vector<int> learnable;
    for (int idx = 0; idx < AbilityFactory::abilitiesCount(); ++idx) {
      const auto sample = AbilityFactory::createByIndex(idx);
      if (!player.hasAbility(sample->getName())) {
        learnable.push_back(idx);
      }
    }
    
    if (game_.difficulty().noAbilityUpgrades) {
      if (learnable.empty()) {
        std::cout << "All abilities learned; upgrades disabled by modifier.\n";
        continue;
      }
      std::cout << "Upgrades disabled by modifier: learn a new ability.\n";
      learnNewAbility(player, learnable);
      continue;
    }

    std::cout << "1. Upgrade existing ability\n";
    if (!learnable.empty()) {
      std::cout << "2. Learn a new ability\n";
    }
    std::cout << "Your choice: ";
    const int choice = input_.readNumber();

    if (choice == 2 && !learnable.empty()) {
      learnNewAbility(player, learnable);
    } else {
      if (choice != 1) {
        std::cout << "Invalid choice, upgrading an existing ability.\n";
      }
      upgradeExistingAbility(player);
    }
  }
}

void GameController::learnNewAbility(Robot& player,
                                     const std::vector<int>& learnable) {
  std::cout << "Available abilities:\n";
  for (std::size_t n = 0; n < learnable.size(); ++n) {
    const auto sample = AbilityFactory::createByIndex(learnable[n]);
    std::cout << n + 1 << ". " << sample->describe() << "\n";
  }

  int pick = 0;
  do {
    std::cout << "Ability number: ";
    pick = input_.readNumber();
  } while (pick < 1 || pick > static_cast<int>(learnable.size()));

  player.addAbility(AbilityFactory::createByIndex(learnable[pick - 1]));
  std::cout << "Learned: " << player.abilities().back()->getName() << "\n";
}

void GameController::upgradeExistingAbility(Robot& player) {
  if (player.abilities().empty()) {
    std::cout << "No abilities to upgrade.\n";
    return;
  }

  std::cout << "Your abilities:\n";
  for (std::size_t n = 0; n < player.abilities().size(); ++n) {
    std::cout << n + 1 << ". " << player.abilities()[n]->describe() << "\n";
  }

  int pick = 0;
  do {
    std::cout << "Ability number: ";
    pick = input_.readNumber();
  } while (pick < 1 || pick > static_cast<int>(player.abilities().size()));

  player.abilities()[pick - 1]->upgrade();
  std::cout << "Upgraded: " << player.abilities()[pick - 1]->getName() << "\n";
}

bool GameController::commandMove(GameCommand command, int& dx, int& dy) const {
  dx = 0;
  dy = 0;
  switch (command) {
    case GameCommand::MoveUp:
      dy = -1;
      return true;
    case GameCommand::MoveDown:
      dy = 1;
      return true;
    case GameCommand::MoveLeft:
      dx = -1;
      return true;
    case GameCommand::MoveRight:
      dx = 1;
      return true;
    default:
      return false;
  }
}

void GameController::handleSaveCommand() {
  if (saveManager_.save(game_, config::kSaveFilePath)) {
    std::cout << "Game saved to " << config::kSaveFilePath << ".\n";
  } else {
    std::cout << "Save failed: cannot write '" << config::kSaveFilePath
              << "'.\n";
  }
}

void GameController::handleLoadCommand() {
  if (saveManager_.load(game_, config::kSaveFilePath)) {
    std::cout << "Game loaded.\n";
    renderCurrentState();
    restartTurnAfterLoad_ =
        true;  // ход игрока начнётся заново с новым состоянием
  } else {
    std::cout << "Load failed: state unchanged.\n";
  }
}

std::string GameController::buildControlsHint() const {
  return "Controls: " + input_.keyFor(GameCommand::MoveUp) + "=Up, " +
         input_.keyFor(GameCommand::MoveDown) + "=Down, " +
         input_.keyFor(GameCommand::MoveLeft) + "=Left, " +
         input_.keyFor(GameCommand::MoveRight) + "=Right, " +
         input_.keyFor(GameCommand::UseAbility) + "=Ability, " +
         input_.keyFor(GameCommand::ToggleView) + "=View, " +
         input_.keyFor(GameCommand::EndTurn) + "=End Turn, " +
         input_.keyFor(GameCommand::SaveGame) + "=Save, " +
         input_.keyFor(GameCommand::LoadGame) + "=Load, " +
         input_.keyFor(GameCommand::ExitToMenu) + "=Menu";
}

void GameController::logInfo(const std::string& message) const {
  if (game_.logger() != nullptr) {
    game_.logger()->logGameInfo(message);
  }
}

void GameController::logError(const std::string& message) const {
  if (game_.logger() != nullptr) {
    game_.logger()->logGameError(message);
  }
}
