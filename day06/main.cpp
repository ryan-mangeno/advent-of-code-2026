#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::unordered_map<int, std::unordered_set<int>>
construct_graph(std::string &input) {
  std::unordered_map<int, std::unordered_set<int>> graph;

  std::ranges::replace(input, '-', ',');
  for (auto line : input | std::views::split('\n')) {
    if (line.empty())
      continue;
    auto nums = line | std::views::split(',') |
                std::views::transform([](auto token) {
                  return std::stoi(std::string(std::string_view(token)));
                }) |
                std::ranges::to<std::vector<int>>();
    int v = nums[0];
    for (int j = 1; j < nums.size(); j++) {
      int e = nums[j];
      graph[v].insert(e);
      graph[e].insert(v);
    }
  }

  return graph;
}

std::unordered_map<int, int>
bfs1(std::unordered_map<int, std::unordered_set<int>> &graph) {
  std::unordered_map<int, int> weights;
  std::unordered_set<int> seen;
  std::queue<int> q;

  int depth = 0;
  for (const auto &[node, neighbors] : graph) {
    if (neighbors.size() <= 3) {
      weights[node] = depth;
      seen.insert(node);
      q.push(node);
    }
  }
  depth += 1;

  while (!q.empty()) {
    int len = q.size();
    for (int _ = 0; _ < len; ++_) {
      int node = q.front();
      q.pop();
      for (int neighbor : graph[node]) {
        if (seen.find(neighbor) == seen.end()) {
          weights[neighbor] = depth;
          seen.insert(neighbor);
          q.push(neighbor);
        }
      }
    }
    depth += 1;
  }

  return weights;
}

std::pair<int,int> bfs2(std::unordered_map<int, std::unordered_set<int>> &graph) {
  std::unordered_map<int, int> weights;
  std::unordered_set<int> seen;
  std::queue<int> q;

  int N = std::sqrt(graph.size());
  int corner_a, corner_b = -1;

  {
    int depth = 0;
    for (const auto &[node, neighbors] : graph) {
      if (neighbors.size() == 2) {
        weights[node] = 0;
        seen.insert(node);
        q.push(node);
        corner_a = node;
        break;
      }
    }
    depth += 1;

    while (!q.empty() && corner_b == -1) {
      int len = q.size();
      for (int _ = 0; _ < len; ++_) {
        int node = q.front();
        q.pop();
        for (int neighbor : graph[node]) {
          if (seen.find(neighbor) == seen.end()) {
            if (depth == N - 1 && graph[neighbor].size() == 2) {
              corner_b = neighbor;
              break;
            }
            weights[neighbor] = depth;
            seen.insert(neighbor);
            q.push(neighbor);
          }
        }
      }
      depth += 1;
    }
  }
  // assume a is bottom left and b is bottom right


  auto get_depths = [&](int id) -> std::unordered_map<int, int> {
    std::unordered_map<int, int> weights;
    std::unordered_set<int> seen;
    std::queue<int> q;
    
    weights[id] = 0;
    seen.insert(id);
    q.push(id);
    int depth = 1;
    while (!q.empty()) {
      int len = q.size();
      for (int _ = 0; _ < len; ++_) {
        int node = q.front();
        q.pop();
        for (int neighbor : graph[node]) {
          if (seen.find(neighbor) == seen.end()) {
            weights[neighbor] = depth;
            seen.insert(neighbor);
            q.push(neighbor);
          }
        }
      }
      depth += 1;
    }
    return weights;
  };
  
  auto map_coords = [&](const auto &bl_depths, const auto &br_depths) -> std::unordered_map<int, std::pair<int,int>> {
    std::unordered_map<int, std::pair<int,int>> coordinates;
      // (0+x) + (0+y) = depth_a
      // (N-1-x) + (0+y) = depth_b
      //  x + y = depth_a
      // -x + y = depth_b - N + 1
      // y = (depth_a + depth_b - N + 1) / 2
      // x = depth_a - y
    for (const auto& [id, depth_a] : bl_depths) {
        int depth_b = br_depths.at(id);

        std::pair<int, int> coord;

        coord.second = (depth_a + depth_b - N + 1) / 2;
        coord.first = depth_a - coord.second;

        coordinates[id] = coord;
    }
    return coordinates;
  };
  
  std::array<std::pair<int,int>, 3> pivots = {
    {
      {47,30}, // id 1
      {29,59}, // id 2
      {56,35}  // id 3
    }
  };

    // about origin 
  auto rotate = [](std::pair<int,int> point) -> std::pair<int,int> {
    return {-point.second, point.first};
  };
  
  // about y axis
  auto reflect = [](std::pair<int,int> point) -> std::pair<int,int> {
    return {-point.first, point.second};
  };

  auto translate_to_fit = [&](std::pair<int, int> c) {
      int dx = pivots[0].first - c.first;
      int dy = pivots[0].second - c.second;

      return std::pair{dx, dy};
  };

  auto orient = [&](std::pair<int, int> point,
                    int rots, bool reflected) {
      for (int i = 0 ; i < rots ; ++i) {
        point = rotate(point);
      }

      if (reflected) {
        point = reflect(point);
      }

      return point;
    };

  std::unordered_map<int, int> a_depths = get_depths(corner_a);
  std::unordered_map<int, int> b_depths = get_depths(corner_b);
  auto coords = map_coords(a_depths, b_depths);
  
  // try enumerations or rot and reflection then try to translate to fit each to determine what operations we need to take
  for (int rots = 0; rots < 4; ++rots) {
    for (int reflected = 0; reflected < 2; ++reflected) {
        auto c1 = orient(coords.at(1), rots, reflected);
        auto c2 = orient(coords.at(2), rots, reflected);
        auto c3 = orient(coords.at(3), rots, reflected);

        auto [dx, dy] = translate_to_fit(c1);

        c1.first += dx;
        c1.second += dy;

        c2.first += dx;
        c2.second += dy;

        c3.first += dx;
        c3.second += dy;

        if (c1 == pivots[0] && c2 == pivots[1] && c3 == pivots[2]) {
          // found!
          int out_id = 2026;
          auto c4 = coords[out_id];
          c4 = orient(c4, rots, reflected);
          c4.first += dx;
          c4.second += dy;
          return c4;
        }
    }
  }
}

int part1(std::string &input) {
  auto graph = construct_graph(input);
  auto weights = bfs1(graph);

  auto it = std::ranges::max_element(weights, {},
                                     [](const auto &p) { return p.second; });
  return it->first;
}
std::pair<int,int> part2(std::string &input) {
  auto graph = construct_graph(input);
  auto coord = bfs2(graph);
  return coord;
}

int main(int argc, char *argv[]) {
  const std::string filename = argc > 1 ? argv[1] : "day05/input.txt";
  std::ifstream file(filename, std::ios::binary | std::ios::ate);
  if (!file) {
    std::println(stderr, "Could not open {}", filename);
    return 1;
  }
  const std::streamsize size = file.tellg();
  if (size < 0) {
    std::println(stderr, "Could not get size of {}", filename);
    return 1;
  }

  std::string input(static_cast<std::size_t>(size), '\0');
  file.seekg(0);
  if (!file.read(input.data(), size)) {
    std::println(stderr, "Could not read {}", filename);
    return 1;
  }

  std::println("Part 1: {}", part1(input));
  auto [x,y] = part2(input);
  std::println("Part 2: ({},{})", x,y);

  return 0;
}
