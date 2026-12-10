#include <algorithm>
#include <array>
#include <cmath>
#include <compare>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <vector>

struct Cooridinate {
  int x;
  int y;

  auto operator+(const Cooridinate &rhs) const -> Cooridinate {
    return Cooridinate{.x = x + rhs.x, .y = y + rhs.y};
  }

  auto operator-(const Cooridinate &rhs) const -> Cooridinate {
    return Cooridinate{.x = x - rhs.x, .y = y - rhs.y};
  }

  auto operator+=(const Cooridinate &rhs) -> Cooridinate & {
    x += rhs.x;
    y += rhs.y;
    return *this;
  }

  auto operator<=>(const Cooridinate &rhs) const = default;
};

struct TreeSquare {

  std::array<Cooridinate, 4> corners{};

  auto operator==(const TreeSquare &rhs) const -> bool {
    // ignore corner order by sorting
    auto self_sorted = corners;
    auto rhs_sorted = rhs.corners;
    std::ranges::sort(self_sorted);
    std::ranges::sort(rhs_sorted);
    return self_sorted == rhs_sorted;
  }
};

auto is_square(std::array<Cooridinate, 4> &points) -> bool {
  std::array<long long, 6> distances{};
  int index = 0;

  for (int i = 0; i < 4; ++i) {
    for (int j = i + 1; j < 4; ++j) {
      const long long dx = points[i].x - points[j].x;
      const long long dy = points[i].y - points[j].y;

      distances[index++] = dx * dx + dy * dy;
    }
  }

  std::ranges::sort(distances);

  // Four equal, nonzero sides and two equal diagonals.
  return distances[0] > 0 && distances[0] == distances[1] &&
         distances[1] == distances[2] && distances[2] == distances[3] &&
         distances[4] == distances[5] && distances[4] == 2 * distances[0];
}

auto search_vertical(std::vector<std::string> &forest, Cooridinate &start)
    -> std::vector<Cooridinate> {
  std::vector<Cooridinate> found{};
  int nrow = forest.size();
  for (int i = 0; i < nrow; i++) {
    if (i == start.x) {
      continue;
    }
    if (forest[i][start.y] == '#') {
      found.push_back(Cooridinate{.x = i, .y = start.y});
    }
  }
  return found;
}

auto search_horizontal(std::vector<std::string> &forest, Cooridinate &start)
    -> std::vector<Cooridinate> {
  std::vector<Cooridinate> found{};
  int ncol = forest[0].size();
  for (int j = 0; j < ncol; j++) {
    if (j == start.y) {
      continue;
    }
    if (forest[start.x][j] == '#') {
      found.push_back(Cooridinate{.x = start.x, .y = j});
    }
  }
  return found;
}

auto search_diagonal(std::vector<std::string> &forest, Cooridinate &start)
    -> std::vector<Cooridinate> {
  std::vector<Cooridinate> found{};
  int row_lim = forest.size();
  int col_lim = forest[0].size();

  // go up and right
  int x_idx = start.x - 1;
  int y_idx = start.y + 1;
  while (x_idx >= 0 && y_idx < col_lim) {
    if (forest[x_idx][y_idx] == '#') {
      found.push_back(Cooridinate{.x = x_idx, .y = y_idx});
    }
    x_idx--;
    y_idx++;
  }

  // go up and left
  x_idx = start.x - 1;
  y_idx = start.y - 1;
  while (x_idx >= 0 && y_idx >= 0) {
    if (forest[x_idx][y_idx] == '#') {
      found.push_back(Cooridinate{.x = x_idx, .y = y_idx});
    }
    x_idx--;
    y_idx--;
  }

  // go down and left
  x_idx = start.x + 1;
  y_idx = start.y - 1;
  while (x_idx < row_lim && y_idx >= 0) {
    if (forest[x_idx][y_idx] == '#') {
      found.push_back(Cooridinate{.x = x_idx, .y = y_idx});
    }
    x_idx++;
    y_idx--;
  }

  // go down and right
  x_idx = start.x + 1;
  y_idx = start.y + 1;
  while (x_idx < row_lim && y_idx < col_lim) {
    if (forest[x_idx][y_idx] == '#') {
      found.push_back(Cooridinate{.x = x_idx, .y = y_idx});
    }
    x_idx++;
    y_idx++;
  }

  return found;
}

auto main(int argc, char *argv[]) -> int {
  if (argc < 2) {
    std::println("Usage: {} <filename>", argv[0]);
    return 1;
  }

  auto part2 = true;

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

  // Read file and save graph
  std::vector<std::string> forest{};
  std::string line;
  while (std::getline(file, line)) {
    forest.push_back(line);
  }
  int num_rows = forest.size();
  int num_cols = forest[0].size();

  // Find squares
  std::vector<TreeSquare> found{};
  if (!part2) {
    for (int i = 0; i < num_rows; i++) {
      for (int j = 0; j < num_cols; j++) {
        if (forest[i][j] == '#') {
          Cooridinate start{.x = i, .y = j};
          auto horizontal = search_horizontal(forest, start);
          auto vertical = search_vertical(forest, start);
          auto diagonal = search_diagonal(forest, start);
          // if one of the vectors is empty the cartesian product will be empty
          for (const auto &[c1, c2, c3] :
               std::views::cartesian_product(horizontal, vertical, diagonal)) {
            TreeSquare candidate{std::array<Cooridinate, 4>{start, c1, c2, c3}};
            if (is_square(candidate.corners) &&
                !std::ranges::contains(found, candidate)) {
              found.push_back(candidate);
            }
          }
        }
      }
    }
  } else {
    // I had to look up the best way to do this, but I am going to find all
    // pairs of trees, calculate pair that would form the square, and see if
    // those tress are in the forest. I am also tired, so we're doing this the
    // naive way
    std::vector<Cooridinate> tree_list{};
    for (int i = 0; i < num_rows; i++) {
      for (int j = 0; j < num_cols; j++) {
        if (forest[i][j] == '#')
          tree_list.push_back(Cooridinate{.x = i, .y = j});
      }
    }
    // form the cartesian product and filter out pairs where both elements are
    // the same
    auto tree_pairs = std::views::cartesian_product(tree_list, tree_list) |
                      std::views::filter([](const auto pair) -> auto {
                        return std::get<0>(pair) < std::get<1>(pair);
                      });
    for (auto [p1, p2] : tree_pairs) {
      // std::println("Checking cooridinate pairs ({},{}) and ({},{})", p1.x,
      // p1.y,
      //              p2.x, p2.y);
      auto x_dist = p1.x - p2.x;
      auto y_dist = p1.y - p2.y;
      // Calculate the four other points
      std::array<Cooridinate, 2> p3{};
      std::array<Cooridinate, 2> p4{};
      // Check perpendicular vectors
      auto perp1 = Cooridinate{.x = -y_dist, .y = x_dist};
      auto perp2 = Cooridinate{.x = y_dist, .y = -x_dist};
      p3[0] = p1 + perp1;
      p3[1] = p1 + perp2;
      p4[0] = p2 + perp1;
      p4[1] = p2 + perp2;
      // std::println("Calculated [({},{}), ({},{})] and [({},{}), ({},{})]",
      //              p3[0].x, p3[0].y, p4[0].x, p4[0].y, p3[1].x, p3[1].y,
      //              p4[1].x, p4[1].y);
      // check if the cooridinates are valid and the points are trees
      for (int i = 0; i < 2; i++) {

        if (p3[i].x >= 0 && p3[i].x < num_rows && p3[i].y >= 0 &&
            p3[i].y < num_cols && forest[p3[i].x][p3[i].y] == '#' &&
            p4[i].x >= 0 && p4[i].x < num_rows && p4[i].y >= 0 &&
            p4[i].y < num_cols && forest[p4[i].x][p4[i].y] == '#') {
          TreeSquare candidate{.corners = {p1, p2, p3[i], p4[i]}};
          if (!std::ranges::contains(found, candidate)) {
            found.push_back(candidate);
          }
        }
      }
    }
  }
  int nfound = found.size();
  std::println("Found {} tree squares", nfound);
  return 0;
}