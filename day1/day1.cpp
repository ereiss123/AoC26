#include <algorithm>
#include <charconv>
#include <expected>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

enum class IntFromStringParseError : std::uint8_t {
  InvalidFormat,
  OutOfRange,
  TrailingCharacters
};

struct LineError {
  std::size_t line_num;
  IntFromStringParseError error;
  std::string line;
};

auto trim(std::string_view view) -> std::string_view {
  const auto first_char = view.find_first_not_of(" \t\n\r\f\v");
  if (first_char == view.npos) { // string is all whitespace
    return {};
  }
  view.remove_prefix(first_char);
  return view;
}

auto parse_int_from_line(std::string_view line) noexcept
    -> std::expected<int, IntFromStringParseError> {
  line = trim(line);
  std::println("{}", line);
  int value{};
  if (line.empty()) {
    return std::unexpected(IntFromStringParseError::InvalidFormat);
  }

  const auto *ptr_last = line.data() + line.size();
  auto [ptr_reader, err] = std::from_chars(line.data(), ptr_last, value);

  if (err == std::errc::result_out_of_range) {
    return std::unexpected(IntFromStringParseError::OutOfRange);
  }
  if (err == std::errc::invalid_argument) {
    return std::unexpected(IntFromStringParseError::InvalidFormat);
  }
  if (ptr_reader != ptr_last) {
    return std::unexpected(IntFromStringParseError::TrailingCharacters);
  }

  return value;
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
  std::string line;
  std::size_t line_num{};
  std::unordered_map<int, int> tracker{};
  while (std::getline(file, line)) {
    ++line_num;

    // trim whitespace
    if (trim(line).empty()) {
      continue;
    }

    // parse line
    auto num = parse_int_from_line(line);
    if (!num) {
      std::println(stderr, "Line Error {}", std::to_underlying(num.error()));
      return 1;
    }

    ++tracker[*num];
  }

  size_t count = std::min<size_t>(3, tracker.size());

  // create a vector of pointers of at least size 3
  using MapValPtr = const std::unordered_map<int, int>::value_type *;
  std::vector<MapValPtr> top_keys(count);
  std::vector<MapValPtr> btm_keys(count);

  // map elements to pointers
  auto ptr_view = tracker | std::views::transform(
                                [](const auto &pair) -> auto { return &pair; });
  std::ranges::partial_sort_copy(
      ptr_view, top_keys,
      [](MapValPtr a, MapValPtr b) -> bool { return a->second > b->second; });

  std::ranges::partial_sort_copy(
      ptr_view, btm_keys,
      [](MapValPtr a, MapValPtr b) -> bool { return a->second < b->second; });

  int result_high = 1;
  int result_low = 1;
  for (int i = 0; i < 3; i++) {
    result_high *= top_keys[i]->first;
    result_low *= btm_keys[i]->first;
  }
  std::println("Top Result: {}\tBtm Result: {}", result_high, result_low);
  return 0;
}