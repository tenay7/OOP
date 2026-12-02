#include "FileRenderScheme.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

#include "TextUtil.hpp"

FileRenderScheme::FileRenderScheme(const std::string& path) { load(path); }

int FileRenderScheme::key(CellCategory category, RenderMode mode) const {
  return static_cast<int>(category) * 4 + static_cast<int>(mode);
}

void FileRenderScheme::load(const std::string& path) {
  std::ifstream in(path);
  if (!in.is_open()) {
    std::cout << "[Render] cannot open '" << path
              << "', standard scheme applied.\n";
    return;
  }

  auto categoryOf = [](const std::string& n, CellCategory& out) {
    if (n == "player") {
      out = CellCategory::Player;
      return true;
    }
    if (n == "enemy") {
      out = CellCategory::Enemy;
      return true;
    }
    if (n == "factory") {
      out = CellCategory::Factory;
      return true;
    }
    if (n == "impassable") {
      out = CellCategory::Impassable;
      return true;
    }
    if (n == "swamp") {
      out = CellCategory::Swamp;
      return true;
    }
    if (n == "status") {
      out = CellCategory::Status;
      return true;
    }
    if (n == "empty") {
      out = CellCategory::Empty;
      return true;
    }
    if (n == "unknown") {
      out = CellCategory::Unknown;
      return true;
    }
    return false;
  };
  auto modeOf = [](const std::string& n, RenderMode& out) {
    if (n == "standard") {
      out = RenderMode::Standard;
      return true;
    }
    if (n == "enemies") {
      out = RenderMode::HighlightEnemies;
      return true;
    }
    if (n == "impassable") {
      out = RenderMode::HighlightImpassable;
      return true;
    }
    if (n == "status") {
      out = RenderMode::HighlightStatus;
      return true;
    }
    return false;
  };
  auto colorOf = [](const std::string& n, const char*& out) {
    if (n == "reset") {
      out = render_color::kReset;
      return true;
    }
    if (n == "red") {
      out = render_color::kRed;
      return true;
    }
    if (n == "green") {
      out = render_color::kGreen;
      return true;
    }
    if (n == "yellow") {
      out = render_color::kYellow;
      return true;
    }
    if (n == "blue") {
      out = render_color::kBlue;
      return true;
    }
    if (n == "dim") {
      out = render_color::kDim;
      return true;
    }
    return false;
  };

  std::map<int, Style> parsed;
  std::string line;
  int lineNumber = 0;
  while (std::getline(in, line)) {
    ++lineNumber;
    const std::string t = TextUtil::trim(line);
    if (t.empty() || t[0] == '#') continue;

    std::istringstream ss(t);
    std::string catName, modeName, symText, colorName;
    CellCategory cat;
    RenderMode mode;
    const char* color = nullptr;
    if (!(ss >> catName >> modeName >> symText >> colorName) ||
        !categoryOf(catName, cat) || !modeOf(modeName, mode) ||
        symText.size() != 1 || !colorOf(colorName, color)) {
      std::cout << "[Render] invalid render config " << path << ":"
                << lineNumber << ", standard scheme applied.\n";
      return; 
    }
    Style s;
    s.symbol = symText[0];
    s.color = color;
    parsed[key(cat, mode)] = s;
  }
  styles_ = std::move(parsed);
}

char FileRenderScheme::symbolFor(CellCategory category, RenderMode mode) const {
  const auto it = styles_.find(key(category, mode));
  if (it != styles_.end()) return it->second.symbol;
  return fallback_.symbolFor(category, mode);
}

std::string FileRenderScheme::colorFor(CellCategory category, RenderMode mode,
                                       bool visible, bool known) const {
  if (!visible && category != CellCategory::Player) return render_color::kDim;
  const auto it = styles_.find(key(category, mode));
  if (it != styles_.end()) return it->second.color;
  return fallback_.colorFor(category, mode, visible, known);
}

std::string FileRenderScheme::modeLabel(RenderMode mode) const {
  return fallback_.modeLabel(mode);
}