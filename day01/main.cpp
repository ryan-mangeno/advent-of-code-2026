#include <cstdio>
#include <fstream>
#include <iterator>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>

long long common_ids(const std::string &input, auto comparator) {

  auto lines_view = std::views::split(input, '\n');
  std::unordered_map<int, int> counts;

  for (auto line : lines_view) {
    if (line.empty())
      continue;

    int num = std::stoi(std::string(line.begin(), line.end()));
    ++counts[num];
  }

  // max queue shape: [frequency, num];
  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                      decltype(comparator)>
      pq(comparator);

  for (const auto [num, count] : counts) {
    pq.push({count, num});
  }
  int top_k = 3;
  long long res = 1;
  for (int i = 0; i < top_k; i++) {
    auto [count, num] = pq.top();
    pq.pop();
    res *= num;
  }

  return res;
}

int main(int argc, char *argv[]) {
  const std::string filename = argc > 1 ? argv[1] : "day01/input.txt";
  std::ifstream file(filename);
  if (!file) {
    std::println(stderr, "Could not open {}", filename);
    return 1;
  }
  const std::string input((std::istreambuf_iterator<char>(file)),
                          std::istreambuf_iterator<char>());

  std::println("Part 1: {}", common_ids(input, std::less<>{}));
  std::println("Part 2: {}", common_ids(input, std::greater<>{}));
}
