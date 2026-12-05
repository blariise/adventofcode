#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

constexpr int max_waypoint = 6;
const std::unordered_map<char, int> waypoints {
  {'r', 1},
  {'o', 2},
  {'y', 3},
  {'g', 4},
  {'b', 5},
  {'v', 6}
};


int CalculateTravel(char a, char b) {
  if (!waypoints.contains(a) || !waypoints.contains(b)) {
    return 0;
  }

  if (waypoints.at(a) > waypoints.at(b)) {
    return max_waypoint - waypoints.at(a) + waypoints.at(b);
  }

  if (waypoints.at(a) == waypoints.at(b)) {
    return max_waypoint;
  }

  return waypoints.at(b) - waypoints.at(a);
}

const std::pair<char, int> GetLongestTravelWaypoint(const std::unordered_map<char, int>& v, char c) {
  std::pair<char, int> max_distance_waypoint { ' ', 0 };
  int max_distance { 0 };

  for (const auto& w : v) {
    int tempTravelDistance = CalculateTravel(c, w.first);
    if (tempTravelDistance > max_distance) {
      max_distance_waypoint = w;
      max_distance = tempTravelDistance;
    }
  }

  return max_distance_waypoint;
}

int main() {
  std::ifstream input("input.txt");
  std::stringstream buffer;

  if (!input.is_open()) {
    std::cout << "Couldnt open file\n";
    return 1;
  }

  std::unordered_map<char, int> waypoints_counter {};
  int part1_result   { 0 };
  char left_c  { 'r' };
  char right_c {};
  char new_line_ascii { 10 };
  while (input.get(right_c) && right_c != new_line_ascii) {
    if (waypoints_counter.contains(right_c)) {
      ++waypoints_counter.at(right_c);
    } else {
      waypoints_counter.insert({right_c, 1});
    }
    part1_result += CalculateTravel(left_c, right_c);
    left_c = right_c;
  }
  std::cout << "Part 1 result: " << part1_result << '\n';

  std::vector<std::pair<char, int>> sorted_waypoints {};
  std::pair<char, int> longest_travel_waypoint {'r', 0};
  while(waypoints_counter.size() > 0) {
    longest_travel_waypoint = GetLongestTravelWaypoint(waypoints_counter, longest_travel_waypoint.first);
    sorted_waypoints.push_back(longest_travel_waypoint);
    waypoints_counter.erase(waypoints_counter.find(longest_travel_waypoint.first));
  }

  char start_c = { 'r' };
  int part2_result { 0 };
  for (int i { 0 }; i < sorted_waypoints.size(); ++i) {
    std::pair x { sorted_waypoints.at(i) };

    part2_result += CalculateTravel(start_c, x.first);
    part2_result += (x.second - 1) * max_waypoint;
    start_c = x.first;
  }

  std::cout << "Part 2 result: " << part2_result << '\n';

  return 0;
}
