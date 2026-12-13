#include <array>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>

#include "exit_with_err.hpp"
#include "open_input_file.hpp"

int main(int argc, char const* const argv[]) {
  // 1. Open input
  std::ifstream fh = open_input_file(argc, argv);

  // 2. All inputs < 1000. Read lines from input and store in an array
  int constexpr max_input = 1000;
  std::array<int, max_input> counts{};
  std::string line;
  while (std::getline(fh, line)) {
    int num = std::stoi(line);
    if (num < 0 || num >= max_input) {
      EXIT_WITH_ERR("Entry ", num, " is out of range");
    }
    counts[num]++;
  }

  // 3. Heap sort counts to find the top 3
  std::priority_queue<std::pair<int, int>> max_pq;
  for (int i = 0; i < max_input; ++i) {
    if (counts[i] > 0) {
      max_pq.push(std::make_pair(counts[i], i));
    }
  }
  int product = 1;
  for (int i = 0; i < 3; ++i) {
    if (max_pq.empty()) {
      EXIT_WITH_ERR("Insufficient counts in queue");
    }
    auto [count, idx] = max_pq.top();
    product *= idx;
    max_pq.pop();
  }

  std::cout << "Product of max 3: " << product << "\n";

  // Part B. Same for bottom 3
  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                      std::greater<std::pair<int, int>>>
      min_pq;
  for (int i = 0; i < max_input; ++i) {
    if (counts[i] > 0) {
      min_pq.push(std::make_pair(counts[i], i));
    }
  }
  int min_product = 1;
  for (int i = 0; i < 3; ++i) {
    if (min_pq.empty()) {
      EXIT_WITH_ERR("Insufficient counts in queue");
    }
    auto [count, idx] = min_pq.top();
    min_product *= idx;
    min_pq.pop();
  }

  std::cout << "Product of min 3: " << min_product << "\n";

  // TODO: remove code duplication
}
