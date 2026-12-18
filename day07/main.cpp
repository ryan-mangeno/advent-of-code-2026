#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

struct Coordinates {
  long long x;
  long long y;
};

struct Offset {
  Coordinates delta;
  std::string from;
};

struct Between {
  std::string first;
  std::string second;
};

using Instruction = std::variant<Coordinates, Offset, Between>;
using Instructions = std::unordered_map<std::string, Instruction>;
using Input = std::vector<std::pair<std::string, Instruction>>;

// Keep every input line, including repeated definitions needed by Part 2.
Input parse_input(std::istream &input) {
  const std::regex at(R"(([A-Z]+) is at ([+-]?[0-9]+),([+-]?[0-9]+))");
  const std::regex from(
      R"(([A-Z]+) is ([+-]?[0-9]+),([+-]?[0-9]+) from ([A-Z]+))");
  const std::regex between(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

  Input lines;
  std::string line;
  std::size_t line_number = 0;
  while (std::getline(input, line)) {
    ++line_number;
    if (line.ends_with('\r'))
      line.pop_back();
    if (line.empty())
      continue;

    std::smatch match;
    if (std::regex_match(line, match, at)) {
      lines.emplace_back(match[1].str(), Coordinates{std::stoll(match[2]),
                                                     std::stoll(match[3])});
    } else if (std::regex_match(line, match, from)) {
      lines.emplace_back(
          match[1].str(),
          Offset{{std::stoll(match[2]), std::stoll(match[3])}, match[4].str()});
    } else if (std::regex_match(line, match, between)) {
      lines.emplace_back(match[1].str(),
                         Between{match[2].str(), match[3].str()});
    } else {
      throw std::runtime_error("Invalid instruction on line " +
                               std::to_string(line_number));
    }
  }
  return lines;
}

Coordinates dfs(const Instructions &instructions, const std::string &loc) {
  const auto &inst = instructions.at(loc);
  if (std::holds_alternative<Coordinates>(inst)) {
    return std::get<Coordinates>(inst);
  } else if (std::holds_alternative<Offset>(inst)) {
    const auto &[delta, from] = std::get<Offset>(inst);
    Coordinates coord = dfs(instructions, from);
    return {coord.x + delta.x, coord.y + delta.y};
  } else {
    const auto &[loc_a, loc_b] = std::get<Between>(inst);
    Coordinates a = dfs(instructions, loc_a);
    Coordinates b = dfs(instructions, loc_b);
    return {(a.x + b.x) / 2, (a.y + b.y) / 2};
  }
}

Coordinates part1(const Input &lines) {
  Instructions instructions;
  for (const auto &[name, inst] : lines)
    instructions.emplace(name, inst);
  return dfs(instructions, "SHOVEL");
}

// Part 2: one row per equation, with x and y in the last two columns
using Matrix = std::vector<std::vector<double>>;
constexpr double zero_tolerance = 1e-10;

std::vector<std::size_t> gauss_jordan(Matrix &matrix,
                                      std::size_t variable_columns) {
  // A column without a pivot has no corresponding row
  std::vector<std::size_t> pivot_rows(variable_columns, matrix.size());
  std::size_t pivot_row = 0;

  for (std::size_t col = 0; col < variable_columns && pivot_row < matrix.size();
       ++col) {
    auto pivot = pivot_row;
    for (auto i = pivot_row + 1; i < matrix.size(); ++i) {
      if (std::abs(matrix[i][col]) > std::abs(matrix[pivot][col]))
        pivot = i;
    }
    if (std::abs(matrix[pivot][col]) < zero_tolerance)
      continue;

    std::swap(matrix[pivot_row], matrix[pivot]);
    auto &row = matrix[pivot_row];
    const auto divisor = row[col];
    for (auto &value : row)
      value /= divisor;

    // Clear this column above and below the pivot.
    for (std::size_t i = 0; i < matrix.size(); ++i) {
      if (i == pivot_row || matrix[i][col] == 0.0)
        continue;

      const auto factor = matrix[i][col];
      for (std::size_t j = 0; j < row.size(); ++j)
        matrix[i][j] -= factor * row[j];
    }
    pivot_rows[col] = pivot_row;
    ++pivot_row;
  }

  for (auto i = pivot_row; i < matrix.size(); ++i) {
    if (std::abs(matrix[i][variable_columns]) > zero_tolerance ||
        std::abs(matrix[i][variable_columns + 1]) > zero_tolerance)
      throw std::runtime_error("Part 2 equations are inconsistent");
  }
  return pivot_rows;
}

std::pair<double, double> part2(const Input &lines) {
  // one column to each name, even if it only appears on the right
  std::unordered_map<std::string, std::size_t> columns;
  for (const auto &[name, inst] : lines) {
    columns.try_emplace(name, columns.size());
    if (const auto *offset = std::get_if<Offset>(&inst)) {
      columns.try_emplace(offset->from, columns.size());
    } else if (const auto *between = std::get_if<Between>(&inst)) {
      columns.try_emplace(between->first, columns.size());
      columns.try_emplace(between->second, columns.size());
    }
  }
  const auto n = columns.size();
  Matrix matrix(lines.size(), std::vector<double>(n + 2, 0));
  for (std::size_t i = 0; i < lines.size(); ++i) {
    const auto &[name, inst] = lines[i];
    auto &row = matrix[i];
    const auto col = columns.at(name);
    if (const auto *coords = std::get_if<Coordinates>(&inst)) {
      // A = (x, y)
      row[col] = 1;
      row[n] = coords->x;
      row[n + 1] = coords->y;
    } else if (const auto *offset = std::get_if<Offset>(&inst)) {
      // A - origin = (dx, dy)
      row[col] = 1;
      row[columns.at(offset->from)] -= 1;
      row[n] = offset->delta.x;
      row[n + 1] = offset->delta.y;
    } else {
      // 2M - A - B = (0, 0)
      const auto &[a, b] = std::get<Between>(inst);
      row[col] = 2;
      row[columns.at(a)] -= 1;
      row[columns.at(b)] -= 1;
    }
  }

  const auto pivot_rows = gauss_jordan(matrix, n);
  const auto x_column = columns.at("X");
  const auto x_row = pivot_rows[x_column];
  if (x_row == matrix.size())
    throw std::runtime_error("Part 2 equations do not uniquely determine X");

  const auto &row = matrix[x_row];
  for (std::size_t col = 0; col < n; ++col) {
    if (col != x_column && std::abs(row[col]) > zero_tolerance)
      throw std::runtime_error("Part 2 equations do not uniquely determine X");
  }
  return {row[n], row[n + 1]};
}

int main(int argc, char *argv[]) {
  const std::string filename = argc > 1 ? argv[1] : "day07/input.txt";
  std::ifstream file(filename);
  if (!file) {
    std::cerr << "Could not open " << filename << '\n';
    return 1;
  }

  try {
    const auto lines = parse_input(file);
    auto [x1, y1] = part1(lines);
    std::cout << "Part 1: (" << x1 << ',' << y1 << ")\n";
    auto [x2, y2] = part2(lines);
    std::cout << std::setprecision(15) << "Part 2: (" << x2 << ',' << y2
              << ")\n";
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
