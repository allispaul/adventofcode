#include <array>
#include <fstream>

#include "exit_with_err.hpp"
#include "open_input_file.hpp"

int color2num(char color) {
  switch (color) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
    default:
      EXIT_WITH_ERR("Unrecognized color", color);
  }
}

int distance_travelled(char current_color, char next_color) {
  int diff = color2num(next_color) - color2num(current_color);
  // wrap to [1, 6]
  int diff_wrapped = ((diff + 5) % 6) + 1;
  return diff_wrapped;
}

int main(int argc, char const* const argv[]) {
  std::ifstream fh = open_input_file(argc, argv);

  // part 1
  char current_color{'r'}, next_color;
  int total_distance{0};
  // collect counts for part 2
  std::array<int, 6> counts{0};
  while (fh >> next_color) {
    counts[color2num(next_color)]++;
    total_distance += distance_travelled(current_color, next_color);
    current_color = next_color;
  }
  std::cout << "Total distance: " << total_distance << "\n";

  // part 2
  // don't have to actually rearrange, can derive optimal distance from counts
  int rearranged_distance{0};
  char prev_color = 'r';
  for (char c : {'r', 'v', 'b', 'g', 'y', 'o'}) {
    int count = counts[color2num(c)];
    if (count > 0) {
      rearranged_distance += distance_travelled(prev_color, c);
      rearranged_distance += 6 * (count - 1);
      prev_color = c;
    }
  }
  std::cout << "Rearranged distance: " << rearranged_distance << "\n";
}
