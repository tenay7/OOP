#ifndef TEXT_UTIL_HPP
#define TEXT_UTIL_HPP

#include <string>

// TextUtil — текстовые помощники парсеров конфигов.
// static оправдан: чистые функции без состояния; заменяют три копии
// trim/toLower.
class TextUtil {
 public:
  static std::string trim(const std::string& text);
  static std::string toLower(const std::string& text);
};

#endif  // TEXT_UTIL_HPP