#ifndef FILE_RENDER_SCHEME_HPP
#define FILE_RENDER_SCHEME_HPP

#include <map>
#include <string>

#include "RenderTypes.hpp"
#include "StandardRenderScheme.hpp"

// FileRenderScheme — схема из config/render.cfg (ЛР3 доп.2).
// Строка: "category mode symbol color". Битый файл -> стандарт + оповещение.
// Отсутствующие записи добираются из стандартной схемы.
class FileRenderScheme {
 public:
  FileRenderScheme() : FileRenderScheme("config/render.cfg") {}
  explicit FileRenderScheme(const std::string& path);

  char symbolFor(CellCategory category, RenderMode mode) const;
  std::string colorFor(CellCategory category, RenderMode mode, bool visible,
                       bool known) const;
  std::string modeLabel(RenderMode mode) const;

 private:
  struct Style {
    char symbol = '.';
    std::string color;
  };

  void load(const std::string& path);
  int key(CellCategory category, RenderMode mode) const;

  std::map<int, Style> styles_;
  StandardRenderScheme fallback_;
};

#endif  // FILE_RENDER_SCHEME_HPP