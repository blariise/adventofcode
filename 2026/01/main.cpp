#include <fstream>
#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>

int main() {
  std::ifstream input("input.txt");
  std::string line {};
  std::unordered_map<int, int> values {};

  if (!input.is_open()) {
    std::cout << "Couldnt open file\n";
    return 1;
  }

  int temp_id {};
  while(std::getline(input, line)) {
    temp_id = std::stoi(line);
    if (values.contains(temp_id)) {
      ++values.at(temp_id);
    } else {
      values.insert({temp_id, 1});
    }
  }
  input.close();

  auto sort_val_desc = [](std::pair<int, int> a, std::pair<int, int> b) {
    return std::get<1>(a) > std::get<1>(b);
  };

  std::vector<std::pair<int, int>> sorted_result {values.begin(), values.end()};
  std::sort(sorted_result.begin(), sorted_result.end(), sort_val_desc);

  int part1_result { 1 };
  for (int i { 0 }; i < 3; ++i) {
    part1_result *= std::get<0>(sorted_result.at(i));
  }
  std::cout << "Part 1 result: " << part1_result << '\n';

  int part2_result { 1 };
  for (int i { static_cast<int>(sorted_result.size() - 1)}; i > (sorted_result.size() - 4); --i) {
    part2_result *= std::get<0>(sorted_result.at(i));
  }
  std::cout << "Part 2 result: " << part2_result << '\n';

  return 0;
}
