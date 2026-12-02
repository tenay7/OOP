#include "TextUtil.hpp"

#include <algorithm>
#include <cctype>

std::string TextUtil::trim(const std::string& text) {
  const auto begin = text.find_first_not_of(" \t\r\n");
  if (begin == std::string::npos) {
    return "";
  }
  const auto end = text.find_last_not_of(" \t\r\n");
  return text.substr(begin, end - begin + 1);
}

std::string TextUtil::toLower(const std::string& text) {
  std::string result = text;
  std::transform(result.begin(), result.end(), result.begin(),
                 [](unsigned char symbol) {
                   return static_cast<char>(std::tolower(symbol));
                 });
  return result;
}