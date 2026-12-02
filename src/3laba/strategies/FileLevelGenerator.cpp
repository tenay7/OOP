#include "FileLevelGenerator.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>

#include "AbilityFactory.hpp"
#include "GameConstants.hpp"
#include "GameField.hpp"
#include "Robot.hpp"
#include "RobotFactory.hpp"
#include "StatusFactory.hpp"
#include "TextUtil.hpp"

FileLevelGenerator::FileLevelGenerator(const std::string& path)
    : sourcePath_(path) {
  parse(path);
  if (levels_.empty()) {
    throw std::runtime_error(path + ": no [level] blocks found");
  }
}

void FileLevelGenerator::parse(const std::string& path) {
  std::ifstream in(path);
  if (!in.is_open()) {
    throw std::runtime_error("cannot open levels file: " + path);
  }

  std::string line;
  int lineNumber = 0;
  LevelDef* cur = nullptr;

  auto coordList = [&](std::istringstream& s,
                       std::vector<std::pair<int, int>>& out) {
    int x, y;
    while (s >> x >> y) out.emplace_back(x, y);
  };

  while (std::getline(in, line)) {
    ++lineNumber;
    const std::string t = TextUtil::trim(line);
    if (t.empty() || t[0] == '#') continue;

    std::istringstream ss(t);
    std::string tag;
    if (!(ss >> tag)) continue;

    if (tag == "[level]") {
      levels_.emplace_back();
      cur = &levels_.back();
      continue;
    }
    if (cur == nullptr) {
      fail(lineNumber, "directive outside of [level] block");
    }

    if (tag == "field") {
      if (!(ss >> cur->width >> cur->height)) fail(lineNumber, "field W H");
      if (cur->width < config::kMinFieldSize ||
          cur->width > config::kMaxFieldSize ||
          cur->height < config::kMinFieldSize ||
          cur->height > config::kMaxFieldSize) {
        fail(lineNumber, "field size out of bounds");
      }
    } else if (tag == "impassable") {
      coordList(ss, cur->impassable);
    } else if (tag == "swamp") {
      coordList(ss, cur->swamp);
    } else if (tag == "status_cell") {
      StatusCellDef sc;
      if (!(ss >> sc.x >> sc.y >> sc.statusName))
        fail(lineNumber, "status_cell x y Name");
      cur->statusCells.push_back(sc);
    } else if (tag == "player") {
      if (!(ss >> cur->playerPos.first >> cur->playerPos.second))
        fail(lineNumber, "player x y");
      cur->hasPlayer = true;
    } else if (tag == "enemy") {
      EnemyDef e;
      std::string isEnemyToken;
      if (!(ss >> e.name >> e.hp >> e.attack >> e.energy >> isEnemyToken >>
            e.x >> e.y)) {
        fail(lineNumber, "enemy Name HP Atk Energy isEnemy x y Ability");
      }
      if (isEnemyToken == "1" || isEnemyToken == "true") {
        e.isEnemy = true;
      } else if (isEnemyToken == "0" || isEnemyToken == "false") {
        e.isEnemy = false;
      } else {
        fail(lineNumber, "isEnemy must be 0/1 or true/false");
      }
      // Имя способности может содержать пробел ("Melee Strike") —
      // дочитываем остаток строки целиком.
      std::string ability;
      if (!std::getline(ss, ability)) {
        fail(lineNumber, "enemy Name HP Atk Energy isEnemy x y Ability");
      }
      e.abilityName = TextUtil::trim(ability);
      if (e.abilityName.empty()) {
        fail(lineNumber, "enemy Name HP Atk Energy isEnemy x y Ability");
      }
      cur->enemies.push_back(e);
    } else if (tag == "factory") {
      FactoryDef f;
      if (!(ss >> f.x >> f.y >> f.period >> f.maxSpawns))
        fail(lineNumber, "factory x y period maxSpawns");
      cur->factories.push_back(f);
    } else {
      fail(lineNumber, "unknown tag '" + tag + "'");
    }
  }

  // Пост-валидация: каждый блок должен иметь field и player
  for (std::size_t i = 0; i < levels_.size(); ++i) {
    const auto& L = levels_[i];
    if (L.width == 0 || L.height == 0) {
      throw std::runtime_error(sourcePath_ + ": block " +
                               std::to_string(i + 1) + " missing 'field'");
    }
    if (!L.hasPlayer) {
      throw std::runtime_error(sourcePath_ + ": block " +
                               std::to_string(i + 1) + " missing 'player'");
    }
    // Проверка координат в пределах поля
    auto inField = [&](int x, int y) {
      return x >= 0 && x < L.width && y >= 0 && y < L.height;
    };
    for (auto& p : L.impassable)
      if (!inField(p.first, p.second))
        throw std::runtime_error(sourcePath_ + ": block " +
                                 std::to_string(i + 1) +
                                 " impassable out of field");
    for (auto& p : L.swamp)
      if (!inField(p.first, p.second))
        throw std::runtime_error(sourcePath_ + ": block " +
                                 std::to_string(i + 1) + " swamp out of field");
    for (auto& s : L.statusCells)
      if (!inField(s.x, s.y))
        throw std::runtime_error(sourcePath_ + ": block " +
                                 std::to_string(i + 1) +
                                 " status_cell out of field");
    if (!inField(L.playerPos.first, L.playerPos.second))
      throw std::runtime_error(sourcePath_ + ": block " +
                               std::to_string(i + 1) + " player out of field");
    for (auto& e : L.enemies)
      if (!inField(e.x, e.y))
        throw std::runtime_error(sourcePath_ + ": block " +
                                 std::to_string(i + 1) + " enemy '" + e.name +
                                 "' out of field");
    for (auto& f : L.factories)
      if (f.x < 0 || f.y < 0 || f.x + config::kFactorySize > L.width ||
          f.y + config::kFactorySize > L.height) {
        throw std::runtime_error(sourcePath_ + ": block " +
                                 std::to_string(i + 1) +
                                 " factory does not fit");
      }
  }
}

void FileLevelGenerator::fail(int line, const std::string& msg) const {
  throw std::runtime_error(sourcePath_ + ":" + std::to_string(line) + ": " +
                           msg);
}

void FileLevelGenerator::generateLevel(GameBase& game, int levelNumber) {
  currentLevel_ = levelNumber;
  if (levelNumber < 1 || levelNumber > static_cast<int>(levels_.size())) {
    throw std::runtime_error("level index out of range");
  }
  const LevelDef& L = levels_[levelNumber - 1];

  game.clearEnemiesAndFactories();
  game.resetField(L.width, L.height);

  for (auto& p : L.impassable)
    game.field().getCell(p.first, p.second).setPassable(false);
  for (auto& p : L.swamp)
    game.field()
        .getCell(p.first, p.second)
        .setMovementCost(config::kSwampMovementCost);
  for (auto& s : L.statusCells) {
    const int idx = StatusFactory::indexByName(s.statusName);
    if (idx < 0) {
      throw std::runtime_error("unknown status '" + s.statusName + "'");
    }
    game.field().getCell(s.x, s.y).addStatus(StatusFactory::createByIndex(idx));
  }

  Robot* player = game.findPlayer();
  if (player == nullptr) {
    game.addRobot(std::make_unique<Robot>(
        "Player", 100, 15, 50, false, L.playerPos.first, L.playerPos.second));
  } else {
    player->setPosition(L.playerPos.first, L.playerPos.second);
  }

  const int percent = game.difficulty().enemyStatPercent;

  for (auto& e : L.enemies) {
    auto bot = std::make_unique<Robot>(
        e.name, e.hp * percent / 100, e.attack * percent / 100,
        e.energy * percent / 100, e.isEnemy, e.x, e.y);
    const int ai = AbilityFactory::indexByName(e.abilityName);
    if (ai >= 0) bot->addAbility(AbilityFactory::createByIndex(ai));
    game.addRobot(std::move(bot));
  }

  for (auto& f : L.factories) {
    game.factories().emplace_back(f.x, f.y, f.period, f.maxSpawns);
    game.factories().back().setEnemyStatPercent(percent);
    game.factories().back().placeOnField(game.field());
  }
}

std::optional<int> FileLevelGenerator::totalLevels() const {
  return static_cast<int>(levels_.size());
}

int FileLevelGenerator::currentLevel() const { return currentLevel_; }

void FileLevelGenerator::setCurrentLevel(int levelNumber) {
  currentLevel_ = levelNumber < 1 ? 1 : levelNumber;
}