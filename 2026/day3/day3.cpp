#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "exit_with_err.hpp"
#include "open_input_file.hpp"

class Grid {
 private:
  std::vector<std::string> grid_;

 public:
  bool read(std::ifstream& fh) {
    std::string line;
    grid_.clear();
    int cols = 0;
    while (std::getline(fh, line)) {
      if (cols == 0) {
        cols = std::ssize(line);
      } else if (cols != std::ssize(line)) {
        // not a square grid
        return false;
      }
      grid_.push_back(line);
    }
    return true;
  }

  int rows() const { return std::ssize(grid_); }
  int cols() const { return std::ssize(grid_[0]); }
  bool in_bounds(int r, int c) {
    return (r >= 0 && r < rows() && c >= 0 && c < cols());
  }
  bool is_tree(int r, int c) {
    // no bounds check
    return (grid_[r][c] == '#');
  }
  // Check if the edge from (r1, c1) to (r2, c2) is the top edge of a square.
  // i.e., the perpendicular edge at (r1, c1) is a quarter-turn clockwise.
  bool is_square(int r1, int c1, int r2, int c2) {
    int r3 = r1 + (c2 - c1);
    int c3 = c1 + (r1 - r2);
    int r4 = r2 + (c2 - c1);
    int c4 = c2 + (r1 - r2);
    // Assume (r1, c1) and (r2, c2) are in bounds
    return (is_tree(r1, c1) && is_tree(r2, c2) && in_bounds(r3, c3) &&
            is_tree(r3, c3) && in_bounds(r4, c4) && is_tree(r4, c4));
  }
};

int main(int argc, char const* const argv[]) {
  std::ifstream fh = open_input_file(argc, argv);

  // Part 1:
  // Goal: count the number of squares of trees in a square array.
  // 1. Read all data to an array.
  Grid grid;
  if (!(grid.read(fh))) {
    EXIT_WITH_ERR("Not a square grid");
  }
  int rows = grid.rows();
  int cols = grid.cols();

  // 2. For each input row r, for each pair of trees in that row at positions
  // a < b, check if this is the top edge of a square. In other words,
  // check that r' = r + (b - a) is in range, and that (r', a), (r', b) are
  // trees. Space: O(n^2) for the array. Time: Each pair in a row requires an
  // O(1) check. Worst-case, we have O(n^2) pairs per row, so O(n^3) time.
  // However, note that there are worst-case O(n^3) squares!
  int squares = 0;
  std::vector<std::pair<int, int>> trees;
  for (int r = 0; r < rows; ++r) {
    std::vector<int> trees_this_row{};
    for (int b = 0; b < cols; ++b) {
      if (grid.is_tree(r, b)) {
        for (int a : trees_this_row) {
          if (grid.is_square(r, a, r, b)) {
            ++squares;
          }
        }
        trees_this_row.push_back(b);
        // vector of all trees for part 2
        trees.push_back({r, b});
      }
    }
  }

  std::cout << "Number of squares: " << squares << "\n";

  // Part 2: allow rotated squares.
  // This is worst-case O(n^4).
  // O(n^4) algorithm: for each pair of trees (r1, c1), (r2, c2),
  // check if they're two vertices of a square.
  // To avoid double-counting:
  // (1) only check such pairs for which (r2, c2) is to the right of and
  // possibly down from (r1, c1);
  // (2) check that the rest of the square is clockwise from this edge
  // (is_square helper function).
  // To avoid having to re-scan the grid we'll store previously seen
  // tree coords in a vector (built in part 1).

  int squares_pt2 = 0;
  for (int idx2 = 0; idx2 < std::ssize(trees); ++idx2) {
    for (int idx1 = 0; idx1 < idx2; ++idx1) {
      auto [r1, c1] = trees[idx1];
      auto [r2, c2] = trees[idx2];
      if (r2 >= r1 && c2 > c1 && grid.is_square(r1, c1, r2, c2)) {
        ++squares_pt2;
      }
    }
  }

  std::cout << "Number of squares, allowing rotations: " << squares_pt2 << "\n";
}
