#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

#include "open_input_file.hpp"

int least_instructions(std::string_view line) {
  // The smallest number of instructions is the least modulus m such that, for
  // each i = 0, ..., m-1, characters at positions i mod m are all either ? or
  // the same non-? character.
  // In practice these loops are short even for the long 20k character line of
  // part 2, because we exit at the first failure.
  for (size_t m = 1; m < line.length(); ++m) {
    bool modulus_works = true;
    for (size_t r = 0; r < m && modulus_works; ++r) {
      char seen = '?';
      for (size_t pos = r; pos < line.length(); pos += m) {
        if (line[pos] != seen && line[pos] != '?') {
          if (seen == '?') {
            seen = line[pos];
          } else {
            modulus_works = false;
          }
        }
      }
    }
    if (modulus_works) {
      return static_cast<int>(m);
    }
  }
  return static_cast<int>(line.length());
}

int main(int argc, char const* const argv[]) {
  std::ifstream fh = open_input_file(argc, argv);

  // Part 1: find the smallest number of print instructions to print each line
  // of the input file. The printer continues to print periodically until it
  // reaches the appropriate length; '?' can be any character.

  int instructions_pt1{0};
  std::string line;
  std::string lines_joined;
  while (std::getline(fh, line)) {
    instructions_pt1 += least_instructions(line);
    lines_joined += line;
  }
  std::cout << "Total instructions, part 1: " << instructions_pt1 << "\n";

  // Part 2: combine all strings into 1 line
  int instructions_pt2 = least_instructions(lines_joined);
  std::cout << "Total instructions, part 2: " << instructions_pt2 << "\n";
}
