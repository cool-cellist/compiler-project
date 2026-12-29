#ifndef VALUE_HPP
#define VALUE_HPP

#include <string>
#include <variant>
#include <cstddef>

using V = std::variant<std::monostate, int, double, std::string, bool, std::nullptr_t>;

#endif