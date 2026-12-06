#include "../_Utils/helpers.h"
#include <cmath>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

vector<int> fewestConnections(const map<int, set<int>> &connections) {
  vector<int> lowestIndexes;

  if (connections.empty()) {
    return lowestIndexes;
  }

  size_t lowestCount = connections.begin()->second.size();

  for (const auto &[key, values] : connections) {
    if (values.size() < lowestCount) {
      lowestCount = values.size();
      lowestIndexes.clear();
    }

    if (values.size() == lowestCount) {
      lowestIndexes.push_back(key);
    }
  }

  return lowestIndexes;
}

map<int, set<int>> removeIndex(map<int, set<int>> connections, int index) {
  connections.erase(index);

  for (auto &[key, values] : connections) {
    values.erase(index);
  }

  return connections;
}

map<int, int> BFSAll(const map<int, set<int>> &connections, int start) {
  map<int, int> distances;

  if (!connections.contains(start)) {
    return distances;
  }

  distances[start] = 0;

  vector<int> currentExplores = {start};
  int distance = 0;

  while (!currentExplores.empty()) {
    vector<int> newExplore;

    for (int explore : currentExplores) {
      for (int neighbour : connections.at(explore)) {
        if (!distances.contains(neighbour)) {
          distances[neighbour] = distance + 1;
          newExplore.push_back(neighbour);
        }
      }
    }

    currentExplores = newExplore;
    distance++;
  }

  return distances;
}

int manhattanDistance(pair<int, int> a, pair<int, int> b) {
  return abs(a.first - b.first) + abs(a.second - b.second);
}

vector<pair<int, int>> findCoords(const map<int, set<int>> &connections,
                                  const map<int, pair<int, int>> &coords,
                                  int target) {

  if (!connections.contains(target) || coords.empty()) {
    return {};
  }

  for (const auto &[key, actual] : coords) {
    if (!connections.contains(key)) {
      return {};
    }
  }

  // Find the four corners of the grid
  vector<int> corners;

  for (const auto &[key, values] : connections) {
    if (values.size() == 2) {
      corners.push_back(key);
    }
  }

  if (corners.size() != 4) {
    cout << "Expected four corners, found " << corners.size() << endl;
    return {};
  }

  // Select the first corner
  int cornerA = corners[0];

  map<int, int> distancesA = BFSAll(connections, cornerA);

  if (distancesA.size() != connections.size()) {
    cout << "Grid is disconnected." << endl;
    return {};
  }

  // Find the closest other corner
  int cornerB = -1;
  int L = -1;

  for (int corner : corners) {
    if (corner == cornerA) {
      continue;
    }

    int distance = distancesA.at(corner);

    if (L == -1 || distance < L) {
      L = distance;
      cornerB = corner;
    }
  }

  map<int, int> distancesB = BFSAll(connections, cornerB);

  // Validate the grid dimensions
  if (connections.size() != static_cast<long long>(L + 1) * (L + 1)) {
    cout << "Grid is not a complete square." << endl;
    return {};
  }

  // Reconstruct every node's local coordinates
  map<int, pair<int, int>> localCoords;
  set<pair<int, int>> occupied;

  for (const auto &[key, values] : connections) {
    int dA = distancesA.at(key);
    int dB = distancesB.at(key);

    int numerator = dA - dB + L;

    if (numerator % 2 != 0) {
      cout << "Invalid grid coordinates." << endl;
      return {};
    }

    int x = numerator / 2;
    int y = dA - x;

    if (x < 0 || x > L || y < 0 || y > L) {
      cout << "Coordinates outside grid." << endl;
      return {};
    }

    if (!occupied.insert({x, y}).second) {
      cout << "Duplicate grid coordinates." << endl;
      return {};
    }

    localCoords[key] = {x, y};
  }

  // Validate every connection
  size_t edgeCount = 0;

  for (const auto &[key, values] : connections) {
    edgeCount += values.size();

    for (int neighbour : values) {
      if (manhattanDistance(localCoords.at(key), localCoords.at(neighbour)) !=
          1) {
        cout << "Invalid grid connection." << endl;
        return {};
      }
    }
  }

  if (edgeCount != 4LL * L * (L + 1)) {
    cout << "Grid has missing connections." << endl;
    return {};
  }

  // Test all eight possible orientations
  set<pair<int, int>> solutions;

  for (bool swapXY : {false, true}) {
    for (int signX : {-1, 1}) {
      for (int signY : {-1, 1}) {

        auto transform = [&](pair<int, int> point) {
          auto [x, y] = point;

          if (swapXY) {
            swap(x, y);
          }

          return make_pair(x * signX, y * signY);
        };

        // Calculate translation using the first known point
        int anchor = coords.begin()->first;

        auto [localX, localY] = transform(localCoords.at(anchor));

        int offsetX = coords.at(anchor).first - localX;
        int offsetY = coords.at(anchor).second - localY;

        bool valid = true;

        // Check orientation against all known coordinates
        for (const auto &[key, actual] : coords) {
          auto [x, y] = transform(localCoords.at(key));

          x += offsetX;
          y += offsetY;

          if (make_pair(x, y) != actual) {
            valid = false;
            break;
          }
        }

        // If orientation matches, calculate target coordinates
        if (valid) {
          auto [x, y] = transform(localCoords.at(target));

          solutions.insert({x + offsetX, y + offsetY});
        }
      }
    }
  }

  return vector<pair<int, int>>(solutions.begin(), solutions.end());
}

int main() {
  auto inputs = parseFile("part1.txt");
  map<int, set<int>> connections;

  regex re(R"(^(\d+)-(\d+(?:,\d+)*)$)");

  // Build the initial map
  for (string line : inputs) {
    smatch match;

    if (regex_match(line, match, re)) {
      int first = stoi(match[1].str());
      stringstream ss(match[2].str());
      string num;

      while (getline(ss, num, ',')) {
        int conn = stoi(num);

        connections[first].insert(conn);
        connections[conn].insert(first);
      }
    }
  }

  // ==================== PART 1 ====================

  map<int, set<int>> remaining = connections;

  // Repeatedly remove the least-connected nodes
  while (remaining.size() > 1) {
    vector<int> lowestIndexes = fewestConnections(remaining);

    // Stop if all remaining nodes have equal connections
    if (lowestIndexes.size() == remaining.size()) {
      break;
    }

    for (int index : lowestIndexes) {
      remaining = removeIndex(remaining, index);
    }
  }

  // Output the middle index
  for (const auto &[key, values] : remaining) {
    cout << "Part 1: " << key << endl;
  }

  // ==================== PART 2 ====================

  map<int, pair<int, int>> coords = {
      {1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};

  // Find the exact coordinates of point 2026
  vector<pair<int, int>> possible = findCoords(connections, coords, 2026);

  if (possible.empty()) {
    cout << "Part 2: No valid coordinates found." << endl;
  } else if (possible.size() == 1) {
    cout << "Part 2: " << possible[0].first << "," << possible[0].second
         << endl;
  } else {
    cout << "Part 2: Multiple possible coordinates:" << endl;

    for (const auto &[x, y] : possible) {
      cout << x << "," << y << endl;
    }
  }

  return 0;
}