// Assumptions about input
//  1. Will only include valid characters
//  2. Will only be one line

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

auto calc_distance(char cur, char dest) -> int {
  // Generate a 2-dimensional vector of distances
  static const std::unordered_map<char, int> waypoint_map = {
      {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
  const int cur_int = waypoint_map.at(cur);
  const int dest_int = waypoint_map.at(dest);
  int distance = dest_int - cur_int;
  if (distance <= 0) {
    distance += 6;
  }
  // std::println("Distance from {} to {}: {}", cur, dest, distance);
  return distance;
}

auto build_priority_table() {
  static const std::vector<char> positions = {'r', 'o', 'y', 'g', 'b', 'v'};
  // Equivalent to python [::-1], reverses a vector
  auto positions_rev =
      positions | std::views::reverse | std::ranges::to<std::vector>();

  // Not as nice as list comprehension but it does the job
  // Generate an unordered list
  auto priority_table =
      positions_rev | std::views::enumerate |
      std::views::transform([&](auto item) -> auto {
        auto [idx, c] = item;
        auto positions_rot = positions_rev;
        std::ranges::rotate(positions_rot, positions_rot.begin() + idx);
        return std::pair(c, positions_rot);
      }) |
      std::ranges::to<std::unordered_map>();
  std::println("priority_table {}", priority_table);

  return priority_table;
}

auto reorder_instructions(std::span<char> instructions,
                          std::unordered_map<char, std::vector<char>> &table)
    -> void {

  char current = 'r';
  for (size_t i = 0; i + 1 < instructions.size(); i++) {
    const auto &priorities = table.at(current);
    auto remaining = instructions.subspan(i);

    for (auto next : priorities) {
      // std::println("Searching for {} in {}", next, remaining);
      if (instructions[i] == next) {
        // std::println("Priority is next!");
        break;
      }
      // if the next character is the current highest priority, then don't
      // search
      auto iter = std::ranges::find(remaining, next);
      if (iter != remaining.end()) {
        // std::println("Swapping!");
        std::iter_swap(remaining.begin(), iter);
        break;
      }
    }
    current = instructions[i];
  }
  // std::println("{}", instructions);
}

auto main(int argc, char *argv[]) -> int {
  if (argc < 2) {
    std::println("Usage: {} <filename>", argv[0]);
    return 1;
  }

  auto part2 = argc > 2;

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

  if (part2) {
    std::println("Reordering instructions");
    std::println("prev {} {}", instructions.size(), instructions);
    auto table = build_priority_table();
    reorder_instructions(instructions, table);
    std::println("ordered {} {}", instructions.size(), instructions);
  }

  int traveled{};
  char current = 'r';
  for (const char &instruction : instructions) {
    traveled += calc_distance(current, instruction);
    current = instruction;
  }
  std::println("Traveled {}", traveled);
  return 0;
}