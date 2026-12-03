// Assumptions about input
//  1. Will only include valid characters
//  2. Will only be one line

#include <filesystem>
#include <fstream>
#include <print>
#include <unordered_map>
#include <vector>

using TableVec = std::vector<std::vector<int>>;
auto calc_distance(char cur, char dest) -> int {
  // Generate a 2-dimensional vector of distances
  std::unordered_map<char, int> waypoint_map = {{'r', 0}, {'o', 1}, {'y', 2},
                                                {'g', 3}, {'b', 4}, {'v', 5}};
  int cur_int = waypoint_map[cur];
  int dest_int = waypoint_map[dest];
  int distance = dest_int - cur_int;
  if (distance <= 0) {
    distance += 6;
  }
  std::println("Distance from {} to {}: {}", cur, dest, distance);
  return distance;
}

auto main(int argc, char *argv[]) -> int {
  if (argc < 2) {
    std::println("Usage: {} <filename>", argv[0]);
    return 1;
  }

  // Check if the file exists
  std::filesystem::path file_path{argv[1]};
  if (!std::filesystem::exists(file_path)) {
    std::println("File {} does not exist", file_path.string());
    return 1;
  }

  std::ifstream file(file_path);
  if (!file.is_open()) {
    std::println("Unable to open file {}", file_path.string());
    return 1;
  }

  std::string instructions;
  std::getline(file, instructions);

  int traveled{};
  char current = 'r';
  for (char instruction : std::string_view(instructions)) {
    traveled += calc_distance(current, instruction);
    current = instruction;
  }
  std::println("Traveled {}", traveled);
  return 0;
}