#include <algorithm>
#include <cmath>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <ranges>
#include <regex>
#include <string>

struct PasswordMetadata {
  std::string seed;
  int64_t start;
  int64_t length;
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

// O(n^2) 1 + 2 + 3 ... extensions
std::string part1(const PasswordMetadata &metadata) {
  std::string ext = metadata.seed;
  int64_t l = 0, r = 0;

  while (ext.size() < metadata.start + metadata.length) {
    auto chunk = ext.substr(l, r - l + 1);
    std::ranges::reverse(chunk);
    ext += chunk;

    r += 2;
    l += 1;
  }

  return ext.substr(metadata.start - 1, metadata.length);
}

std::string part2(const PasswordMetadata &metadata) {

  int64_t seed_len = metadata.seed.size();

  auto smallest_n = [&](int64_t target_idx) -> int64_t {
    if (target_idx < seed_len) {
      return 0;
    }
    // n(n+1)/2 + seed_len >= target_idx + 1
    // n(n+1)/2 >= target_idx + 1 - seed_len
    // n^2 + n >= 2 (target_idx + 1 - seen_len)
    // n^2 + n - 2(target_idx+1-seed_len) >= 0
    int64_t c = -2 * (target_idx + 1 - seed_len);
    int64_t a = 1;
    int64_t b = 1;
    // -b + sqrt(b^2 - 4ac) / 2a, + for the pos root
    double root = (-1 * b + std::sqrt(b * b - 4 * a * c)) / (2.0 * a);

    bool is_fractional = root != std::floor(root);
    return (is_fractional) ? std::ceil(root) : root;
  };

  auto sum_n = [](int64_t n) -> int64_t { return n * (n + 1) / 2; };

  // O(loglog i)
  std::function<int64_t(int64_t)> map_idx = [&](int64_t i) -> int64_t {
    int64_t n = smallest_n(i);
    int64_t total_len = seed_len + sum_n(n);
    int64_t end_offset = total_len - 1 - i;
    // n corresponds to how many times we need to copy characters
    // ex: abc (seed), abc -> abca : n=1, abcacb : n=2 etc
    // step n is copying starting at the n-1th char to the 2n-1th char
    int64_t idx = n - 1 + end_offset;
    if (idx >= seed_len) {
      return map_idx(idx);
    } else {
      return idx;
    }
  };

  const auto start_idx = metadata.start - 1;
  const auto end_idx = start_idx + metadata.length;
  std::string pwd(metadata.length, '\0');

  // O(P loglog i)
  for (int64_t i = start_idx; i < end_idx; ++i) {
    pwd[i - start_idx] = metadata.seed[map_idx(i)];
  }
  return pwd;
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

  std::string input(static_cast<std::int64_t>(size), '\0');
  file.seekg(0);
  if (!file.read(input.data(), size)) {
    std::println(stderr, "Could not read {}", filename);
    return 1;
  }

  PasswordMetadata pm = parse_input(input);
  std::string pass_password1 = part1(pm);
  std::println("Part 1: Password - {}", pass_password1);
  pm.start += 100000000000000;
  std::string pass_password2 = part2(pm);
  std::println("Part 2: Password - {}", pass_password2);
}
