#include <algorithm>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <regex>
#include <string>

struct PasswordMetadata {
  std::string seed;
  size_t start;
  size_t length;
};

PasswordMetadata parse_input(const std::string &input) {

  const std::regex seed_r(R"(Seed: ([a-z]+))");
  const std::regex start_r(R"(Password start: ([0-9]+))");
  const std::regex len_r(R"(Password length: ([0-9]+))");

  PasswordMetadata metadata;

  for (const auto &line : input | std::views::split('\n')) {
    std::string text = std::string(line.begin(), line.end());
    if (!text.empty() && text.back() == '\r') {
      text.pop_back();
    }
    if (text.empty()) {
      continue;
    }

    std::smatch match;
    if (std::regex_match(text, match, seed_r)) {
      metadata.seed = match[1];
    } else if (std::regex_match(text, match, start_r)) {
      metadata.start = std::stoi(match[1].str());
    } else if (std::regex_match(text, match, len_r)) {
      metadata.length = std::stoi(match[1].str());
    } else {
      std::println(stderr, "Unrecognized metadata : {}", text);
    }
  }
  return metadata;
}

std::string part1(const PasswordMetadata &metadata) {
  std::string ext = metadata.seed;
  int l = 0, r = 0;

  while (r < metadata.start + metadata.length) {
    auto chunk = ext.substr(l, r - l + 1);
    std::ranges::reverse(chunk);
    ext += chunk;

    r += 2;
    l += 1;
  }

  return ext.substr(metadata.start - 1, metadata.length);
}

int main(int argc, char *argv[]) {
  const std::string filename = argc > 1 ? argv[1] : "day08/input.txt";
  std::ifstream file(filename, std::ios::binary | std::ios::ate);
  if (!file) {
    std::println(stderr, "Failed to open file: {}", filename);
    return 1;
  }

  const std::streamsize size = file.tellg();
  if (size < 0) {
    std::println(stderr, "Failed to read file size");
    return 1;
  }

  std::string input(static_cast<std::size_t>(size), '\0');
  file.seekg(0);
  if (!file.read(input.data(), size)) {
    std::println(stderr, "Could not read {}", filename);
    return 1;
  }

  PasswordMetadata pm = parse_input(input);
  std::string pass_password = part1(pm);
  std::println("Part 1: Password - {}", pass_password);
}
