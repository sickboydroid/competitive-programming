#pragma once

#include "./prettyprint.hpp"

template <typename T>
void print_one(std::ostream& os, const T& t) {
  os << t;
}

template <typename T, typename... Args>
void print_one(std::ostream& os, const T& t, const Args&... args) {
  os << t;
  ((os << " " << args), ...);  // Default separator
}

template <typename... Args>
void debug(const Args&... args) {
  print_one(std::cerr, args...);
  std::cerr << '\n';
}

// With custom separator
template <typename... Args>
void debugSep(const std::string& sep, const Args&... args) {
  bool first = true;
  ((std::cerr << (first ? "" : sep) << args, first = false), ...);
  std::cerr << '\n';
}

template <typename... Args>
void debugnl(const Args&... args) {
  ((std::cerr << args << '\n'), ...);
}

template <typename... Args>
void debugcsv(const Args&... args) {
  bool first = true;
  ((std::cerr << (first ? "" : ",") << args, first = false), ...);
  std::cerr << '\n';
}
