#include <fstream>
#include <print>
#include <ranges>
#include <string>

int min_instruction(const std::string_view &line_view) {
  int min_len = line_view.size();

  for (size_t len = 1; len < line_view.size(); len++) {
    std::string candidate{line_view.substr(0, len)};
    bool match = true;

    for (size_t i = 0; i < line_view.size(); i += len) {
      std::string_view sub = line_view.substr(i, len);

      for (size_t k = 0; k < sub.size(); k++) {
        if (sub[k] != candidate[k] && sub[k] != '?') {
          if (candidate[k] == '?') {
            candidate[k] = sub[k];
          } else {
            match = false;
            break;
          }
        }
      }
    }
    if (match) {
      min_len = len;
      break;
    }
  }

  return min_len;
}

int total_min_instructions(const std::string &input) {
  int instructions = 0;
  for (auto line : input | std::views::split('\n')) {
    instructions += min_instruction(std::string_view{line});
  }
  return instructions;
}

int main(int argc, char *argv[]) {
  const std::string filename = argc > 1 ? argv[1] : "day04/input.txt";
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

  std::println("Total instructions, Part 1: {}", total_min_instructions(input));
  std::erase(input, '\n'); // make seperate barcode lines into 1 barcode
  std::println("Total instructions, Part 2: {}", total_min_instructions(input));

  return 0;
}
