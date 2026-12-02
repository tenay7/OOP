#ifndef RENDER_TYPES_HPP
#define RENDER_TYPES_HPP

// Режимы отображения (ЛР2 доп.3) и категории клеток для схем вывода (ЛР3 доп.2).
enum class RenderMode {
  Standard,
  HighlightEnemies,
  HighlightImpassable,
  HighlightStatus
};

enum class CellCategory {
  Player,
  Enemy,
  Factory,
  Impassable,
  Swamp,
  Status,
  Empty,
  Unknown
};

namespace render_color {
constexpr const char* kReset = "\033[0m";
constexpr const char* kRed = "\033[31m";
constexpr const char* kGreen = "\033[32m";
constexpr const char* kYellow = "\033[33m";
constexpr const char* kBlue = "\033[34m";
constexpr const char* kDim = "\033[2m";
}  // namespace render_color

#endif  // RENDER_TYPES_HPP