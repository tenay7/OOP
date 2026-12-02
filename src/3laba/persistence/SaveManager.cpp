#include "SaveManager.hpp"

#include <filesystem>
#include <fstream>
#include <utility>

#include "AbilityFactory.hpp"
#include "GameDifficulty.hpp"
#include "ILogger.hpp"
#include "StatusFactory.hpp"

// === Запись ===

bool SaveManager::save(const GameBase& game, const std::string& path) const {
  const std::filesystem::path filePath(path);
  if (filePath.has_parent_path()) {
    std::error_code code;
    std::filesystem::create_directories(filePath.parent_path(), code);
  }

  std::ofstream out(path);
  if (!out.is_open()) {
    emitProgram(LogLevel::ProgramError, "Save failed: cannot write " + path);
    return false;
  }

  out << "LAB3SAVE " << kSaveVersion << "\n";
  out << "level " << game.currentLevel() << "\n";
  out << "result " << static_cast<int>(game.result()) << "\n";
  int modeTag;
  const auto total = game.totalLevels();
  if (!total.has_value()) {
    modeTag = config::kEndlessModeTag;  // -1: бесконечный
  } else if (game.isFixedFileMode()) {
    modeTag = config::kFixedFileModeTag;  // -2: из файла
  } else {
    modeTag = total.value();  // N: случайные уровни
  }
  out << "mode " << modeTag << "\n";

  const auto& d = game.difficulty();
  out << "difficulty " << static_cast<int>(d.level) << ' ' << d.enemyStatPercent
      << ' ' << d.oneAbilityPerTurn << ' ' << d.randomStatusEachTurn << ' '
      << d.keepStatusesBetweenLevels << ' ' << d.noAbilityUpgrades << "\n";

  const GameField& field = game.field();
  out << "field " << field.getWidth() << " " << field.getHeight() << "\n";
  for (int y = 0; y < field.getHeight(); ++y) {
    for (int x = 0; x < field.getWidth(); ++x) {
      writeCell(out, field.getCell(x, y), x, y);
    }
  }
  for (const auto& robot : game.robots()) {
    if (robot) {
      writeRobot(out, *robot);
    }
  }
  for (const auto& factory : game.factories()) {
    writeFactory(out, factory);
  }
  out << "end\n";

  const bool written = static_cast<bool>(out);
  if (written) {
    emitProgram(LogLevel::ProgramInfo, "Game saved to " + path);
  } else {
    emitProgram(LogLevel::ProgramError, "Save failed: write error " + path);
  }
  return written;
}

void SaveManager::writeCell(std::ostream& out, const Cell& cell, int x,
                            int y) const {
  out << "cell " << x << ' ' << y << ' ' << cell.isPassable() << ' '
      << cell.getMovementCost() << ' ' << cell.isVisited() << ' '
      << cell.statuses().size();
  for (const auto& status : cell.statuses()) {
    out << ' ' << StatusFactory::indexByName(status->getName()) << ' '
        << status->getStateValue();
  }
  out << "\n";
}

void SaveManager::writeRobot(std::ostream& out, const Robot& robot) const {
  out << "robot " << robot.getName() << ' ' << robot.isEnemy() << ' '
      << robot.getHealthPoints() << ' ' << robot.getMaxHealthPoints() << ' '
      << robot.getAttack() << ' ' << robot.getCurrentEnergy() << ' '
      << robot.getMaxEnergy() << ' ' << robot.getCurrentXp() << ' '
      << robot.getXpForRank() << ' ' << robot.getRank() << ' ' << robot.getX()
      << ' ' << robot.getY() << ' ' << robot.getSpeed() << ' '
      << robot.getVisibilityRadius() << ' ' << robot.getPendingRankUps() << ' '
      << robot.abilities().size() << ' ' << robot.statuses().size();
  for (const auto& ability : robot.abilities()) {
    out << ' ' << AbilityFactory::indexByName(ability->getName()) << ' '
        << ability->getUpgradeParam();
  }
  for (const auto& status : robot.statuses()) {
    out << ' ' << StatusFactory::indexByName(status->getName()) << ' '
        << status->getStateValue();
  }
  out << "\n";
}

void SaveManager::writeFactory(std::ostream& out,
                               const RobotFactory& factory) const {
  out << "factory " << factory.getX() << ' ' << factory.getY() << ' '
      << factory.getSpawnPeriod() << ' ' << factory.getMaxSpawns() << ' '
      << factory.getTurnsLeft() << ' ' << factory.getSpawnedCount() << "\n";
}

// === Чтение ===

bool SaveManager::load(GameBase& game, const std::string& path) const {
  SaveData data;
  if (!readSave(path, data)) {
    emitProgram(LogLevel::ProgramError,
                "Load failed: unreadable or missing save " + path);
    return false;
  }
  if (!validate(data)) {
    emitProgram(LogLevel::ProgramError,
                "Load failed: invalid save data " + path);
    return false;
  }
  apply(game, data);
  emitProgram(LogLevel::ProgramInfo, "Game loaded from " + path);
  return true;
}

bool SaveManager::readSave(const std::string& path, SaveData& data) const {
  std::ifstream in(path);
  if (!in.is_open()) {
    return false;
  }

  bool headerRead = false;
  std::string line;
  while (std::getline(in, line)) {
    std::istringstream stream(line);
    std::string tag;
    if (!(stream >> tag) || tag[0] == '#') {
      continue;  // пустая строка или комментарий
    }

    if (!headerRead) {
      if (tag != "LAB3SAVE" || !(stream >> data.version) ||
          data.version != kSaveVersion) {
        return false;
      }
      headerRead = true;
      continue;
    }

    if (tag == "level") {
      if (!(stream >> data.level) || data.level < 1) return false;
      data.hasLevel = true;
    } else if (tag == "result") {
      if (!(stream >> data.result)) return false;
      data.hasResult = true;
    } else if (tag == "field") {
      if (!(stream >> data.width >> data.height)) return false;
      data.hasField = true;
    } else if (tag == "cell") {
      if (!parseCell(stream, data)) return false;
    } else if (tag == "robot") {
      if (!parseRobot(stream, data)) return false;
    } else if (tag == "factory") {
      if (!parseFactory(stream, data)) return false;
    } else if (tag == "end") {
      return data.hasLevel && data.hasResult && data.hasField;
    } else if (tag == "mode") {
      if (!(stream >> data.mode)) return false;
    } else if (tag == "difficulty") {
      int lvl = 0, percent = 0, a = 0, b = 0, c = 0, e = 0;
      if (!(stream >> lvl >> percent >> a >> b >> c >> e)) return false;
      if (lvl < 0 || lvl > 2 || percent < 1) return false;
      data.difficulty.level = static_cast<Difficulty>(lvl);
      data.difficulty.enemyStatPercent = percent;
      data.difficulty.oneAbilityPerTurn = a != 0;
      data.difficulty.randomStatusEachTurn = b != 0;
      data.difficulty.keepStatusesBetweenLevels = c != 0;
      data.difficulty.noAbilityUpgrades = e != 0;
      data.hasDifficulty = true;
    } else {
      return false;  // неизвестная секция
    }
  }
  return false;  // файл оборвался без end
}

bool SaveManager::parseCell(std::istringstream& stream, SaveData& data) const {
  CellData cell;
  int passable = 0;
  int visited = 0;
  int statusCount = 0;
  if (!(stream >> cell.x >> cell.y >> passable >> cell.cost >> visited >>
        statusCount)) {
    return false;
  }
  if (statusCount < 0 || cell.cost < config::kMinMovementCost) return false;
  cell.passable = passable != 0;
  cell.visited = visited != 0;
  for (int i = 0; i < statusCount; ++i) {
    StatusData status;
    if (!(stream >> status.type >> status.value)) return false;
    cell.statuses.push_back(status);
  }
  data.cells.push_back(std::move(cell));
  return true;
}

bool SaveManager::parseRobot(std::istringstream& stream, SaveData& data) const {
  RobotData robot;
  int isEnemy = 0;
  if (!(stream >> robot.name >> isEnemy >> robot.health >> robot.maxHealth >>
        robot.attack >> robot.energy >> robot.maxEnergy >> robot.xp >>
        robot.xpForRank >> robot.rank >> robot.x >> robot.y >> robot.speed >>
        robot.visibility >> robot.pending)) {
    return false;
  }
  robot.isEnemy = isEnemy != 0;

  int abilityCount = 0;
  int statusCount = 0;
  if (!(stream >> abilityCount >> statusCount)) return false;
  if (abilityCount < 0 || statusCount < 0) return false;

  for (int i = 0; i < abilityCount; ++i) {
    AbilityData ability;
    if (!(stream >> ability.type >> ability.param)) return false;
    robot.abilities.push_back(ability);
  }
  for (int i = 0; i < statusCount; ++i) {
    StatusData status;
    if (!(stream >> status.type >> status.value)) return false;
    robot.statuses.push_back(status);
  }
  data.robots.push_back(std::move(robot));
  return true;
}

bool SaveManager::parseFactory(std::istringstream& stream,
                               SaveData& data) const {
  FactoryData factory;
  if (!(stream >> factory.x >> factory.y >> factory.period >>
        factory.maxSpawns >> factory.turnsLeft >> factory.spawned)) {
    return false;
  }
  data.factories.push_back(factory);
  return true;
}

// === Валидация ===

bool SaveManager::validate(const SaveData& data) const {
  if (!data.hasLevel || !data.hasResult || !data.hasField) return false;
  if (data.result < 0 ||
      data.result > static_cast<int>(GameBase::GameResult::NextLevel)) {
    return false;
  }
  if (data.mode != config::kEndlessModeTag &&
      data.mode != config::kFixedFileModeTag && data.mode < 1)
    return false;
  if (data.width < config::kMinFieldSize ||
      data.width > config::kMaxFieldSize ||
      data.height < config::kMinFieldSize ||
      data.height > config::kMaxFieldSize) {
    return false;
  }
  if (static_cast<int>(data.cells.size()) != data.width * data.height) {
    return false;
  }

  std::vector<bool> seen(data.cells.size(), false);
  for (const auto& cell : data.cells) {
    if (cell.x < 0 || cell.x >= data.width || cell.y < 0 ||
        cell.y >= data.height) {
      return false;
    }
    const int index = cell.y * data.width + cell.x;
    if (seen[index]) return false;  // клетка описана дважды
    seen[index] = true;
    for (const auto& status : cell.statuses) {
      if (status.type < 0 || status.type >= config::kStatusCount) return false;
    }
  }

  int players = 0;
  for (const auto& robot : data.robots) {
    if (!robot.isEnemy) {
      ++players;
      if (robot.health < config::kMinStatValue) return false;  // мёртвый игрок
    }
    if (robot.x < 0 || robot.x >= data.width || robot.y < 0 ||
        robot.y >= data.height) {
      return false;
    }
    if (robot.maxHealth < config::kMinStatValue || robot.health < 0 ||
        robot.health > robot.maxHealth) {
      return false;
    }
    if (robot.attack < config::kMinStatValue) return false;
    if (robot.maxEnergy < 0 || robot.energy < 0 ||
        robot.energy > robot.maxEnergy) {
      return false;
    }
    if (robot.rank < config::kInitialRank || robot.xp < 0 ||
        robot.xpForRank <= 0) {
      return false;
    }
    if (robot.speed < config::kMinStatValue ||
        robot.visibility < config::kMinStatValue || robot.pending < 0) {
      return false;
    }
    for (const auto& ability : robot.abilities) {
      if (ability.type < 0 || ability.type >= config::kAbilityCount) {
        return false;
      }
    }
    for (const auto& status : robot.statuses) {
      if (status.type < 0 || status.type >= config::kStatusCount) {
        return false;
      }
    }
  }
  if (players != 1) return false;  // ровно один живой игрок

  for (const auto& factory : data.factories) {
    if (factory.x < 0 || factory.y < 0 ||
        factory.x + config::kFactorySize > data.width ||
        factory.y + config::kFactorySize > data.height) {
      return false;
    }
    if (factory.period < 1 || factory.maxSpawns < 0 || factory.turnsLeft < 1 ||
        factory.spawned < 0 || factory.spawned > factory.maxSpawns) {
      return false;
    }
  }
  return true;
}

// === Применение ===

void SaveManager::apply(GameBase& game, const SaveData& data) const {
  game.clearLevel();
  game.resetField(data.width, data.height);

  for (const auto& cell : data.cells) {
    Cell& target = game.field().getCell(cell.x, cell.y);
    target.setPassable(cell.passable);
    target.setMovementCost(cell.cost);
    target.setVisited(cell.visited);
    target.clearStatuses();
    for (const auto& status : cell.statuses) {
      target.addStatus(StatusFactory::createByIndex(status.type, status.value));
    }
  }

  for (const auto& robotData : data.robots) {
    // Конструктор требует health >= 1, поэтому создаём «живым» на максимуме,
    // затем выставляем сохранённое значение (включая 0 у мёртвых врагов).
    auto robot = std::make_unique<Robot>(robotData.name, robotData.maxHealth,
                                         robotData.attack, robotData.maxEnergy,
                                         robotData.isEnemy, robotData.x,
                                         robotData.y, robotData.visibility);
    robot->setMaxHealthPoints(robotData.maxHealth);
    robot->setHealthPoints(robotData.health);
    robot->setMaxEnergy(robotData.maxEnergy);
    robot->setCurrentEnergy(robotData.energy);
    robot->setXpForRank(robotData.xpForRank);
    robot->setCurrentXp(robotData.xp);
    robot->setRank(robotData.rank);
    robot->setSpeed(robotData.speed);
    robot->setPendingRankUps(robotData.pending);
    for (const auto& ability : robotData.abilities) {
      robot->addAbility(
          AbilityFactory::createByIndex(ability.type, ability.param));
    }
    for (const auto& status : robotData.statuses) {
      robot->addStatus(StatusFactory::createByIndex(status.type, status.value));
    }
    game.addRobot(std::move(robot));
  }

  for (const auto& factoryData : data.factories) {
    game.factories().emplace_back(factoryData.x, factoryData.y,
                                  factoryData.period, factoryData.maxSpawns);
    RobotFactory& factory = game.factories().back();
    factory.setTurnsLeft(factoryData.turnsLeft);
    factory.setSpawnedCount(factoryData.spawned);
  }

  game.setCurrentLevel(data.level);
  game.setResult(static_cast<GameBase::GameResult>(data.result));
  if (data.hasDifficulty) {
    game.setDifficulty(data.difficulty);
  }
}

bool SaveManager::peekMode(const std::string& path, int& mode) const {
  SaveData data;
  if (!readSave(path, data)) {
    emitProgram(LogLevel::ProgramError, "No valid save at " + path);
    return false;
  }
  mode = data.mode;
  return true;
}

void SaveManager::setLogger(ILogger* logger) { logger_ = logger; }

void SaveManager::emitProgram(LogLevel level,
                              const std::string& message) const {
  if (logger_ != nullptr) {
    logger_->log(level, message);
  }
}