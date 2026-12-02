#ifndef STANDARD_RENDER_SCHEME_HPP
#define STANDARD_RENDER_SCHEME_HPP

#include <string>

#include "RenderTypes.hpp"

// StandardRenderScheme — стандартная схема (ЛР1–2): символы/цвета зашиты в
// коде.
class StandardRenderScheme {
 public:
  char symbolFor(CellCategory category, RenderMode mode) const;
  std::string colorFor(CellCategory category, RenderMode mode, bool visible,
                       bool known) const;
  std::string modeLabel(RenderMode mode) const;
};

#endif  // STANDARD_RENDER_SCHEME_HPP