#include <algorithm>
#include <fstream>
#include <print>
#include <unordered_map>

const std::unordered_map<char, int> color_to_index{
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

constexpr std::array<std::array<int, 6>, 6> adj{{{6, 1, 2, 3, 4, 5},
                                                 {5, 6, 1, 2, 3, 4},
                                                 {4, 5, 6, 1, 2, 3},
                                                 {3, 4, 5, 6, 1, 2},
                                                 {2, 3, 4, 5, 6, 1},
                                                 {1, 2, 3, 4, 5, 6}}};

int distance_part1(const std::string &program) {
  int total_distance = 0;
  char cur_color = 'r';

  for (const char next_color : program) {
    if (color_to_index.find(next_color) == color_to_index.end())
      continue;

    int next_idx = color_to_index.at(next_color);
    int cur_idx = color_to_index.at(cur_color);
    total_distance += adj[cur_idx][next_idx];
    cur_color = next_color;
  }

  return total_distance;
}

int distance_part2(std::string &program) {

  std::array<int, 6> counts{}; // all six counts start at 0

  for (char c : program) {
    auto it = color_to_index.find(c);
    if (it == color_to_index.end())
      continue;

    ++counts[it->second];
  }

  // start at 'r' : 0
  int base = 0;
  int cur_color = 0;
  counts[0] += 1;
  int total_distance = 0;

  for (int step = 0; step != 6; ++step) {
    int next_color = (((base - step) % 6) + 6) % 6;

    if (counts[next_color] == 0)
      continue;

    int transition_distance =
        adj[cur_color][next_color] == 6 ? 0 : adj[cur_color][next_color];

    total_distance += 6 * (counts[next_color] - 1);
    cur_color = next_color;
    total_distance += transition_distance;
  }

  return total_distance;
}

int main(int argc, char *argv[]) {

  const std::string filename = argc > 1 ? argv[1] : "day62/input.txt";
  std::ifstream file(filename);
  if (!file) {
    std::println(stderr, "Could not open {}", filename);
    return 1;
  }
  std::string input((std::istreambuf_iterator<char>(file)),
                    std::istreambuf_iterator<char>());

  int d1 = distance_part1(input);
  int d2 = distance_part2(input);

  std::println("Base Distance: {}", d1);
  std::println("Max Distance: {}", d2);
}
