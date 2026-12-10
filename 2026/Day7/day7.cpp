#include "../_Utils/helpers.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

using Coords = map<string, pair<double, double>>;
using Relatives = multimap<string, tuple<int, int, string>>;
using Betweens = multimap<string, pair<string, string>>;
using Keys = set<string>;

using BigTup = tuple<Coords, Relatives, Betweens, Keys>;

vector<string> matchRegex(const string &input, const string &pattern) {
  regex re(pattern);
  smatch matches;
  vector<string> result;

  if (regex_match(input, matches, re)) {
    for (size_t i = 1; i < matches.size(); i++) {
      result.push_back(matches[i].str());
    }
  }

  return result;
}

BigTup parseTypes(vector<string> inputs) {
  string pat1 = R"(\s*(\w+) is at ([+-]?\d+),([+-]?\d+)\s*)";
  string pat2 = R"(\s*(\w+) is ([+-]?\d+),([+-]?\d+) from (\w+)\s*)";
  string pat3 = R"(\s*(\w+) is between (\w+) and (\w+)\s*)";

  Coords coords;
  Relatives relatives;
  Betweens betweens;
  Keys keys;

  for (const string &line : inputs) {
    auto result1 = matchRegex(line, pat1);
    auto result2 = matchRegex(line, pat2);
    auto result3 = matchRegex(line, pat3);

    if (!result1.empty()) {
      keys.insert(result1[0]);

      pair<double, double> pos = {stod(result1[1]), stod(result1[2])};

      if (coords.contains(result1[0]) && coords.at(result1[0]) != pos) {
        cerr << "Conflicting absolute coordinates: " << result1[0] << endl;
      } else {
        coords[result1[0]] = pos;
      }

    } else if (!result2.empty()) {
      keys.insert(result2[0]);
      keys.insert(result2[3]);

      relatives.emplace(result2[0], make_tuple(stoi(result2[1]),
                                               stoi(result2[2]), result2[3]));

    } else if (!result3.empty()) {
      keys.insert(result3[0]);
      keys.insert(result3[1]);
      keys.insert(result3[2]);

      betweens.emplace(result3[0], make_pair(result3[1], result3[2]));

    } else {
      cout << "No match: " << line << endl;
    }
  }

  return {coords, relatives, betweens, keys};
}

bool replaceCoords(Coords &coords, const Relatives &relatives,
                   const Betweens &betweens) {
  bool changed = false;

  // Resolve relative coordinates in BOTH directions
  for (const auto &[name, relative] : relatives) {
    auto [dx, dy, from] = relative;

    bool hasName = coords.contains(name);
    bool hasFrom = coords.contains(from);

    // Forward
    if (!hasName && hasFrom) {
      auto [x, y] = coords.at(from);

      coords[name] = {x + dx, y + dy};
      changed = true;
    }

    // Backward
    else if (hasName && !hasFrom) {
      auto [x, y] = coords.at(name);

      coords[from] = {x - dx, y - dy};
      changed = true;
    }
  }

  // Resolve midpoint coordinates in ALL three directions
  for (const auto &[name, between] : betweens) {
    auto [from, to] = between;

    bool hasName = coords.contains(name);
    bool hasFrom = coords.contains(from);
    bool hasTo = coords.contains(to);

    // Calculate midpoint
    if (!hasName && hasFrom && hasTo) {
      auto [x1, y1] = coords.at(from);
      auto [x2, y2] = coords.at(to);

      coords[name] = {(x1 + x2) / 2.0, (y1 + y2) / 2.0};

      changed = true;
    }

    // Calculate first endpoint
    else if (hasName && !hasFrom && hasTo) {
      auto [mx, my] = coords.at(name);
      auto [x2, y2] = coords.at(to);

      coords[from] = {2 * mx - x2, 2 * my - y2};

      changed = true;
    }

    // Calculate second endpoint
    else if (hasName && hasFrom && !hasTo) {
      auto [mx, my] = coords.at(name);
      auto [x1, y1] = coords.at(from);

      coords[to] = {2 * mx - x1, 2 * my - y1};

      changed = true;
    }
  }

  return changed;
}

void exportCSV(const Coords &coords) {
  ofstream file("coords.csv");

  file << "Name,X,Y\n";
  file << setprecision(17);

  for (const auto &[name, pos] : coords) {
    file << name << "," << pos.first << "," << pos.second << "\n";
  }
}
#include <algorithm>
#include <cmath>

void solveRemaining(Coords &coords, const Relatives &relatives,
                    const Betweens &betweens, const Keys &keys) {

  map<string, int> indices;

  // Only include coordinates that are still unknown
  for (const auto &key : keys) {
    if (!coords.contains(key)) {
      int index = indices.size();
      indices[key] = index;
    }
  }

  int n = indices.size();

  if (n == 0)
    return;

  vector<vector<long double>> matrix;

  // Add an equation, substituting already known coordinates
  auto addEquation = [&](initializer_list<pair<string, int>> terms,
                         long double x, long double y) {
    vector<long double> row(n + 2, 0);

    for (const auto &[name, coefficient] : terms) {
      if (coords.contains(name)) {
        x -= coefficient * coords.at(name).first;
        y -= coefficient * coords.at(name).second;
      } else {
        row[indices.at(name)] += coefficient;
      }
    }

    row[n] = x;
    row[n + 1] = y;

    matrix.push_back(row);
  };

  // Relative: B - A = offset
  for (const auto &[name, rel] : relatives) {
    auto [dx, dy, from] = rel;

    addEquation({{name, 1}, {from, -1}}, dx, dy);
  }

  // Between: 2M - A - B = 0
  for (const auto &[name, between] : betweens) {
    auto [from, to] = between;

    addEquation({{name, 2}, {from, -1}, {to, -1}}, 0, 0);
  }

  // Gaussian elimination
  const long double EPS = 1e-9L;

  int rows = matrix.size();
  int rank = 0;

  vector<int> pivots(n, -1);

  for (int col = 0; col < n && rank < rows; col++) {
    int pivot = rank;

    for (int r = rank + 1; r < rows; r++) {
      if (abs(matrix[r][col]) > abs(matrix[pivot][col]))
        pivot = r;
    }

    if (abs(matrix[pivot][col]) < EPS)
      continue;

    swap(matrix[pivot], matrix[rank]);

    long double divisor = matrix[rank][col];

    for (int c = 0; c < n + 2; c++)
      matrix[rank][c] /= divisor;

    for (int r = 0; r < rows; r++) {
      if (r == rank)
        continue;

      long double factor = matrix[r][col];

      if (abs(factor) < EPS)
        continue;

      for (int c = 0; c < n + 2; c++)
        matrix[r][c] -= factor * matrix[rank][c];
    }

    pivots[col] = rank;
    rank++;
  }

  // Check for contradictory equations
  for (int r = rank; r < rows; r++) {
    if (abs(matrix[r][n]) > EPS || abs(matrix[r][n + 1]) > EPS) {
      cerr << "Contradictory instructions\n";
      return;
    }
  }

  // Extract every uniquely determined coordinate
  for (const auto &[name, index] : indices) {
    int row = pivots[index];

    if (row == -1)
      continue;

    bool solved = true;

    for (int col = 0; col < n; col++) {
      if (col != index && abs(matrix[row][col]) > EPS) {
        solved = false;
        break;
      }
    }

    if (solved) {
      coords[name] = {static_cast<double>(matrix[row][n]),
                      static_cast<double>(matrix[row][n + 1])};
    }
  }
}

int main() {
  auto inputs = parseFile("part1.txt");
  auto [coords, relatives, betweens, keys] = parseTypes(inputs);

  // First resolve everything possible using simple substitution
  while (coords.size() < keys.size()) {
    if (!replaceCoords(coords, relatives, betweens))
      break;
  }

  cout << "Resolved by substitution: " << coords.size() << "/" << keys.size()
       << endl;

  // Solve remaining simultaneous equations
  solveRemaining(coords, relatives, betweens, keys);

  cout << "Total resolved: " << coords.size() << "/" << keys.size() << endl;

  // Part One
  if (coords.contains("SHOVEL")) {
    auto [x, y] = coords.at("SHOVEL");
    cout << "Part 1: " << x << "," << y << endl;
  }

  // Part Two
  if (coords.contains("X")) {
    auto [x, y] = coords.at("X");
    cout << "Part 2: " << x << "," << y << endl;
  } else {
    cout << "X could not be resolved" << endl;
  }

  exportCSV(coords);

  return 0;
}