#include "open_input_file.hpp"

#include "exit_with_err.hpp"

std::ifstream open_input_file(int argc, char const* const argv[]) {
  if (argc <= 1) {
    EXIT_WITH_ERR("No input file supplied");
  }
  char const* filename{argv[1]};
  std::ifstream fh(filename);
  if (!fh.is_open()) {
    EXIT_WITH_ERR("Couldn't open file");
  }
  return fh;
}
