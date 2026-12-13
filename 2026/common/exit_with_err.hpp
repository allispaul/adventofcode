#ifndef AOC_2026_COMMON_EXIT_WITH_ERR_HPP
#define AOC_2026_COMMON_EXIT_WITH_ERR_HPP

#include <cstdlib>
#include <iostream>

template <typename... Args>
[[noreturn]] void exit_with_err(const char* file, int line,
                               const Args&... args) {
  std::cerr << file << ':' << line << ": ";
  (std::cerr << ... << args) << '\n';
  std::exit(EXIT_FAILURE);
}

#define EXIT_WITH_ERR(...) exit_with_err(__FILE__, __LINE__, __VA_ARGS__)

#endif
