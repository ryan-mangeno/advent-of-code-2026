#include <fstream>
#include <print>
#include <string>
#include <vector>

// pt1 + pt2
int num_squares(const std::vector<std::string> &grid) {
  int squares = 0;
  for (std::size_t r = 0; r < grid.size(); r++) {
    for (std::size_t c = 0; c < grid[r].size(); c++) {
      for (std::size_t a = 1; r + a < grid.size() && c + a < grid[r].size();
           a++) {
        for (size_t rot = 0; rot < a; rot++) {
          int tl_c = c + rot;
          int tl_r = r;

          int tr_c = c + a;
          int tr_r = r + rot;

          int br_c = c + a - rot;
          int br_r = r + a;

          int bl_c = c;
          int bl_r = r + a - rot;

          if (c + a >= grid[0].size())
            continue;

          if (grid[tl_r][tl_c] == '#' && grid[tr_r][tr_c] == '#' &&
              grid[br_r][br_c] == '#' && grid[bl_r][bl_c] == '#') {
            squares += 1;
          }
        }
      }
    }
  }
  return squares;
}

int main(int argc, char *argv[]) {
  const std::string file_name = (argc > 1) ? argv[1] : "day03/input.txt";
  std::ifstream file(file_name);

  if (!file) {
    std::println("Failed to open file: {}", file_name);
    return 1;
  }

  std::vector<std::string> grid;
  std::string line;
  while (std::getline(file, line)) {
    grid.emplace_back(line);
  }

  std::println("Number of squares: {}", num_squares(grid));

  return 0;
}
