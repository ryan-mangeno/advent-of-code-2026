#include <cmath>
#include <fstream>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

// operations

// append(0, 1) -> 1, append(22, 3) -> 223, single num append with buttons
int append(int a, int b) {
  if (b == 0)
    return a * 10;

  int digits = static_cast<int>(std::log10(b)) + 1;
  return a * (digits * 10) + b;
};

// replace, N, A->B: replace(102, 2, 8) -> 108
int replace(int val, int a, int b) {
  int out = 0;
  int place = 1;
  do {
    int ones_digit = val % 10;
    out += ((ones_digit == a) ? b : ones_digit) * place;

    place *= 10;
    val /= 10;
  } while (val != 0);

  return out;
}

int dec_to_oct(int val) {
  int out = 0;
  int place = 1;
  while (val != 0) {
    int r = val % 8;
    int q = val / 8;

    out = out + place * r;
    place *= 10;
    val /= 8;
  }

  return out;
}

enum ops { APP, MUL, DIV, REPL, OCT, BKSP };
ops button_to_op(const auto &button) {
  if (button.contains('*'))
    return MUL;
  if (button.contains('/'))
    return DIV;
  if (button.contains("oct"))
    return OCT;
  if (button.contains("bksp"))
    return BKSP;
  if (button.contains("-"))
    return REPL;
  else
    return APP;
}

int apply_op(const std::string_view &button, int screen) {
  switch (button_to_op(button)) {

  case APP: {
    auto pos = button.find('[');
    int num = button[pos + 1] - '0';
    screen = append(screen, num);
    break;
  }

  case MUL: {
    auto pos = button.find('*');
    int num = button[pos + 1] - '0';
    screen *= num;
    break;
  }

  case DIV: {
    auto pos = button.find('/');
    int num = button[pos + 1] - '0';
    screen /= num;
    break;
  }

  case REPL: {
    auto pos = button.find('-');
    int a = button[pos - 1] - '0';
    int b = button[pos + 2] - '0';
    screen = replace(screen, a, b);
    break;
  }

  case BKSP:
    screen /= 10;
    break;

  case OCT:
    screen = dec_to_oct(screen);
    break;
  }

  return screen;
}

void dfs(std::unordered_set<int> &seen,
         const std::vector<std::string_view> &buttons, int k, int screen,
         int i) {
  if (i == k) {
    return;
  }

  for (int j = 0; j < buttons.size(); j++) {
    const std::string_view &button = buttons[j];
    int new_screen = apply_op(button, screen);
    seen.insert(new_screen);
    dfs(seen, buttons, k, new_screen, i + 1);
  }
}

void dfs(std::unordered_set<int> &seen,
         const std::vector<std::string_view> &buttons, int screen) {
  for (int j = 0; j < buttons.size(); j++) {
    const std::string_view &button = buttons[j];
    int new_screen = apply_op(button, screen);
    if (seen.find(new_screen) == seen.end()) {
      if (new_screen != 0 && (std::log10(new_screen) + 1) < 5) {
        seen.insert(new_screen);
        dfs(seen, buttons, new_screen);
      }
    }
  }
}

int part1(const std::vector<std::string_view> &buttons) {
  std::unordered_set<int> seen{};
  dfs(seen, buttons, 3, 0, 0);
  return std::accumulate(seen.begin(), seen.end(), 0);
}

int part2(const std::vector<std::string_view> &buttons) {
  std::unordered_set<int> seen{};
  dfs(seen, buttons, 0);
  return std::accumulate(seen.begin(), seen.end(), 0);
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

  const auto tokens = input | std::views::split(' ') |
                      std::views::transform([](auto &&range) {
                        return std::string_view(range);
                      }) |
                      std::ranges::to<std::vector>();

  std::println("Part 1: {}", part1(tokens));
  std::println("Part 2: {}", part2(tokens));

  return 0;
}
