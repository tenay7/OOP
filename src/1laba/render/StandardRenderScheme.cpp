#include "StandardRenderScheme.hpp"

char StandardRenderScheme::symbolFor(CellCategory category, RenderMode) const {
  switch (category) {
    case CellCategory::Player:
      return '@';
    case CellCategory::Unknown:
      return '?';
    case CellCategory::Factory:
      return 'F';
    case CellCategory::Enemy:
      return 'E';
    case CellCategory::Impassable:
      return '#';
    case CellCategory::Swamp:
      return '~';
    case CellCategory::Status:
      return '!';
    case CellCategory::Empty:
      return '.';
  }
  return '.';
}

std::string StandardRenderScheme::colorFor(CellCategory category,
                                           RenderMode mode, bool visible,
                                           bool known) const {
  if (category == CellCategory::Player) return render_color::kGreen;
  if (visible && category == CellCategory::Enemy &&
      mode == RenderMode::HighlightEnemies)
    return render_color::kRed;
  if (known && category == CellCategory::Impassable &&
      mode == RenderMode::HighlightImpassable)
    return render_color::kBlue;
  if (known && category == CellCategory::Status &&
      mode == RenderMode::HighlightStatus)
    return render_color::kYellow;
  return visible ? render_color::kReset : render_color::kDim;
}

std::string StandardRenderScheme::modeLabel(RenderMode mode) const {
  switch (mode) {
    case RenderMode::Standard:
      return "Standard";
    case RenderMode::HighlightEnemies:
      return std::string("Highlight Enemies ") + render_color::kRed +
             "(E=Red)" + render_color::kReset;
    case RenderMode::HighlightImpassable:
      return std::string("Highlight Impassable ") + render_color::kBlue +
             "(#=Blue)" + render_color::kReset;
    case RenderMode::HighlightStatus:
      return std::string("Highlight Status ") + render_color::kYellow +
             "(!=Yellow)" + render_color::kReset;
  }
  return "Standard";
}