#ifndef RENDERER_H
#define RENDERER_H

#include <iostream>
#include <string>
#include <vector>

#include "ConsoleSupport.hpp"
#include "GameField.hpp"
#include "RenderTypes.hpp"
#include "Robot.hpp"
#include "RobotFactory.hpp"

// Renderer — слой View (MVC). TScheme выбирает схему вывода:
// StandardRenderScheme или FileRenderScheme (ЛР3 доп.2).
template <typename TScheme>
class Renderer {
 public:
  void render(const GameField& field, const std::vector<Robot*>& robots,
              const std::vector<RobotFactory>& factories) const;
  void toggleMode();

 private:
  static constexpr int kModeCount = 4;

  void drawHeader() const;
  void drawGrid(const GameField& field, const Robot* player,
                const std::vector<Robot*>& robots,
                const std::vector<RobotFactory>& factories) const;
  void drawStats(const std::vector<Robot*>& robots, const Robot* player) const;
  CellCategory categoryOf(const Cell& cell, bool visible, bool discovered,
                          bool factoryHere, const Robot* robotHere) const;

  TScheme scheme_;
  RenderMode mode_ = RenderMode::Standard;
};

template <typename TScheme>
void Renderer<TScheme>::toggleMode() {
  mode_ = static_cast<RenderMode>((static_cast<int>(mode_) + 1) % kModeCount);
}

template <typename TScheme>
void Renderer<TScheme>::drawHeader() const {
  std::cout << "[View Mode: " << scheme_.modeLabel(mode_)
            << "]  (Press V to change)\n";
}

template <typename TScheme>
CellCategory Renderer<TScheme>::categoryOf(const Cell& cell, bool visible,
                                           bool discovered, bool factoryHere,
                                           const Robot* robotHere) const {
  if (robotHere != nullptr && !robotHere->isEnemy())
    return CellCategory::Player;
  if (!visible && !discovered) return CellCategory::Unknown;
  if (factoryHere) return CellCategory::Factory;
  if (visible && robotHere != nullptr) return CellCategory::Enemy;
  if (!cell.isPassable()) return CellCategory::Impassable;
  if (cell.getMovementCost() > 1) return CellCategory::Swamp;
  if (cell.hasStatuses()) return CellCategory::Status;
  return CellCategory::Empty;
}

template <typename TScheme>
void Renderer<TScheme>::render(
    const GameField& field, const std::vector<Robot*>& robots,
    const std::vector<RobotFactory>& factories) const {
  ConsoleSupport::enableAnsiColors();
  ConsoleSupport::clearScreen();

  drawHeader();

  const Robot* player = nullptr;
  for (const Robot* r : robots) {
    if (r != nullptr && !r->isEnemy() && r->isAlive()) {
      player = r;
      break;
    }
  }
  drawGrid(field, player, robots, factories);
  std::cout << "\n";
  drawStats(robots, player);
}

template <typename TScheme>
void Renderer<TScheme>::drawGrid(
    const GameField& field, const Robot* player,
    const std::vector<Robot*>& robots,
    const std::vector<RobotFactory>& factories) const {
  std::cout << "   ";
  for (int x = 0; x < field.getWidth(); ++x) std::cout << (x % 10) << " ";
  std::cout << "\n";
  for (int y = 0; y < field.getHeight(); ++y) {
    std::cout << (y % 10) << "  ";
    for (int x = 0; x < field.getWidth(); ++x) {
      const bool visible =
          (player != nullptr) && field.isVisibleNow(*player, x, y);
      const bool discovered = field.isDiscovered(x, y);
      bool factoryHere = false;
      for (const auto& f : factories)
        if (f.coversCell(x, y)) {
          factoryHere = true;
          break;
        }
      const Robot* robotHere = nullptr;
      for (const Robot* r : robots)
        if (r != nullptr && r->isAlive() && r->getX() == x && r->getY() == y) {
          robotHere = r;
          break;
        }
      const Cell& cell = field.getCell(x, y);
      const CellCategory cat =
          categoryOf(cell, visible, discovered, factoryHere, robotHere);
      std::cout << scheme_.colorFor(cat, mode_, visible, visible || discovered)
                << scheme_.symbolFor(cat, mode_) << render_color::kReset << " ";
    }
    std::cout << "\n";
  }
}

template <typename TScheme>
void Renderer<TScheme>::drawStats(const std::vector<Robot*>& robots,
                                  const Robot* player) const {
  if (player != nullptr && player->isAlive()) {
    std::cout << "Player Stats:\n";
    std::cout << "HP: " << player->getHealthPoints() << "/"
              << player->getMaxHealthPoints() << "\n";
    std::cout << "Energy: " << player->getCurrentEnergy() << "/"
              << player->getMaxEnergy() << "\n";
    std::cout << "Rank: " << player->getRank() << "\n";
    std::cout << "XP: " << player->getCurrentXp() << "/"
              << player->getXpForRank() << "\n";
    std::cout << "Statuses: ";
    if (player->statuses().empty())
      std::cout << "None";
    else
      for (const auto& s : player->statuses()) std::cout << s->getName() << " ";
    std::cout << "\nAbilities: ";
    if (player->abilities().empty())
      std::cout << "None";
    else
      for (const auto& a : player->abilities())
        std::cout << a->getName() << " ";
    std::cout << "\n";
  }
  for (const Robot* r : robots) {
    if (r == nullptr || !r->isAlive() || r == player) continue;
    std::cout << (r->isEnemy() ? "Enemy " : "Ally  ") << r->getName()
              << " HP: " << r->getHealthPoints() << "/"
              << r->getMaxHealthPoints() << " Statuses: ";
    if (r->statuses().empty())
      std::cout << "None";
    else
      for (const auto& s : r->statuses()) std::cout << s->getName() << " ";
    std::cout << "\n";
  }
}

#endif  // RENDERER_H