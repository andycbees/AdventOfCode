#include "../_Utils/helpers.h"
#include <array>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ================= PART 1 =================

char getCell(const vector<vector<char>> &pcb, int x, int y) {
  if (y < 0 || y >= static_cast<int>(pcb.size()) || x < 0 ||
      x >= static_cast<int>(pcb[y].size())) {
    return '#';
  }

  return pcb[y][x];
}

bool checkPipe(const vector<vector<char>> &pcb, int x, int y, bool up,
               bool right, bool down, bool left) {

  char neighbours[] = {getCell(pcb, x, y - 1), getCell(pcb, x + 1, y),
                       getCell(pcb, x, y + 1), getCell(pcb, x - 1, y)};

  bool needsConnection[] = {up, right, down, left};

  static const string connecting[] = {"F7|", "7J-", "LJ|", "FL-"};

  static const string nonConnecting[] = {"#JL-", "#FL|", "#F7-", "#7J|"};

  int connected = 0;
  int blocked = 0;

  for (int d = 0; d < 4; d++) {
    char c = neighbours[d];

    if (c == '.') {
      continue;
    }

    if (needsConnection[d]) {
      if (connecting[d].find(c) == string::npos) {
        return false;
      }
      connected++;
    } else {
      if (nonConnecting[d].find(c) == string::npos) {
        return false;
      }
      blocked++;
    }
  }

  return connected == 2 || blocked == 2;
}

bool checkHoriz(const vector<vector<char>> &pcb, int x, int y) {
  return checkPipe(pcb, x, y, false, true, false, true);
}

bool checkVert(const vector<vector<char>> &pcb, int x, int y) {
  return checkPipe(pcb, x, y, true, false, true, false);
}

bool checkF(const vector<vector<char>> &pcb, int x, int y) {
  return checkPipe(pcb, x, y, false, true, true, false);
}

bool check7(const vector<vector<char>> &pcb, int x, int y) {
  return checkPipe(pcb, x, y, false, false, true, true);
}

bool checkL(const vector<vector<char>> &pcb, int x, int y) {
  return checkPipe(pcb, x, y, true, true, false, false);
}

bool checkJ(const vector<vector<char>> &pcb, int x, int y) {
  return checkPipe(pcb, x, y, true, false, false, true);
}

char checkAll(int x, int y, const vector<vector<char>> &pcb) {
  if (checkHoriz(pcb, x, y))
    return '-';
  if (checkVert(pcb, x, y))
    return '|';
  if (checkF(pcb, x, y))
    return 'F';
  if (check7(pcb, x, y))
    return '7';
  if (checkJ(pcb, x, y))
    return 'J';
  if (checkL(pcb, x, y))
    return 'L';

  return '.';
}

// ================= SHARED FUNCTIONS =================

long long calcScore(const vector<vector<char>> &pcb) {
  long long runningCount = 0;

  for (int j = 0; j < pcb.size(); j++) {
    for (int i = 0; i < pcb[j].size(); i++) {

      int base = 0;

      switch (pcb[j][i]) {
      case '|':
        base = 2;
        break;
      case '-':
        base = 3;
        break;
      case 'F':
        base = 5;
        break;
      case '7':
        base = 7;
        break;
      case 'L':
        base = 11;
        break;
      case 'J':
        base = 13;
        break;
      }

      long long mult = 1 + j + i * 1000LL;
      runningCount += base * mult;
    }
  }

  return runningCount;
}

void printPCB(const vector<vector<char>> &pcb) {
  for (const auto &row : pcb) {
    for (char c : row) {
      cout << c;
    }
    cout << '\n';
  }
}

// ================= PART 2 =================

// 0 = Up, 1 = Down, 2 = Left, 3 = Right
using Dirs = vector<vector<array<int, 4>>>;

// Direction indices
constexpr int UP = 0;
constexpr int DOWN = 1;
constexpr int LEFT = 2;
constexpr int RIGHT = 3;

// Direction states
constexpr int UNKNOWN = 0;
constexpr int CONNECTED = 1;
constexpr int BLOCKED = -1;

// Movement
constexpr array<int, 4> dx = {0, 0, -1, 1};
constexpr array<int, 4> dy = {-1, 1, 0, 0};

constexpr array<int, 4> opposite = {1, 0, 3, 2};

// Convert a pipe character into its directions
array<int, 4> getDirections(char c) {
  switch (c) {
  case '|':
    return {1, 1, -1, -1};
  case '-':
    return {-1, -1, 1, 1};
  case 'F':
    return {-1, 1, -1, 1};
  case '7':
    return {-1, 1, 1, -1};
  case 'L':
    return {1, -1, -1, 1};
  case 'J':
    return {1, -1, 1, -1};
  case '#':
    return {-1, -1, -1, -1};
  default:
    return {0, 0, 0, 0};
  }
}

// Initialise directions vector
Dirs initialiseDirections(const vector<vector<char>> &pcb) {
  Dirs directions;

  for (int y = 0; y < pcb.size(); y++) {
    directions.emplace_back(pcb[y].size());

    for (int x = 0; x < pcb[y].size(); x++) {
      directions[y][x] = getDirections(pcb[y][x]);
    }
  }

  return directions;
}

// Safely update a direction
// Returns false if contradictory information is found
bool setDirection(int &current, int value, bool &changed) {

  // No new information
  if (value == UNKNOWN || current == value) {
    return true;
  }

  // Contradiction
  if (current != UNKNOWN) {
    return false;
  }

  current = value;
  changed = true;

  return true;
}

// Work out opposing connections
bool opposingDirectionCalc(Dirs &directions, const vector<vector<char>> &pcb,
                           bool &changed) {

  for (int y = 0; y < pcb.size(); y++) {
    for (int x = 0; x < pcb[y].size(); x++) {

      if (pcb[y][x] == '#') {
        continue;
      }

      for (int d = 0; d < 4; d++) {

        int nx = x + dx[d];
        int ny = y + dy[d];

        int &current = directions[y][x][d];

        // Board edges and obstructions are blocked
        if (getCell(pcb, nx, ny) == '#') {
          if (!setDirection(current, BLOCKED, changed)) {
            return false;
          }

          continue;
        }

        // Opposite direction on neighbouring tile
        int &other = directions[ny][nx][opposite[d]];

        // Neighbour informs current tile
        if (!setDirection(current, other, changed)) {
          return false;
        }

        // Current tile informs neighbour
        if (!setDirection(other, current, changed)) {
          return false;
        }
      }
    }
  }

  return true;
}

// Look for pairs of obstructions or connections
bool processDirections(Dirs &directions, const vector<vector<char>> &pcb,
                       bool &changed) {

  for (int y = 0; y < pcb.size(); y++) {
    for (int x = 0; x < pcb[y].size(); x++) {

      if (pcb[y][x] == '#') {
        continue;
      }

      int connected = 0;
      int blocked = 0;

      for (int state : directions[y][x]) {
        if (state == CONNECTED)
          connected++;
        if (state == BLOCKED)
          blocked++;
      }

      // Impossible trace
      if (connected > 2 || blocked > 2) {
        return false;
      }

      // Two connections means remaining directions are blocked
      // Two blockages means remaining directions are connected
      if (connected == 2 || blocked == 2) {

        int value = connected == 2 ? BLOCKED : CONNECTED;

        for (int &state : directions[y][x]) {
          if (state == UNKNOWN) {
            setDirection(state, value, changed);
          }
        }
      }
    }
  }

  return true;
}

// Follow confirmed directions
// Never visit the same point twice
vector<pair<int, int>> followPath(const Dirs &directions,
                                  const vector<vector<char>> &pcb,
                                  vector<vector<int>> &visited, int x, int y,
                                  int id) {

  vector<pair<int, int>> path = {{x, y}};

  visited[y][x] = id;

  for (size_t i = 0; i < path.size(); i++) {

    auto [cx, cy] = path[i];

    for (int d = 0; d < 4; d++) {

      // Only follow confirmed connections
      if (directions[cy][cx][d] != CONNECTED) {
        continue;
      }

      int nx = cx + dx[d];
      int ny = cy + dy[d];

      // Check valid position
      if (getCell(pcb, nx, ny) == '#') {
        continue;
      }

      // Check neighbour connects back
      if (directions[ny][nx][opposite[d]] != CONNECTED) {
        continue;
      }

      // Don't visit same place twice
      if (visited[ny][nx] != -1) {
        continue;
      }

      visited[ny][nx] = id;

      path.push_back({nx, ny});
    }
  }

  return path;
}

// Prevent connections which would form isolated loops
bool preventSmallLoops(Dirs &directions, const vector<vector<char>> &pcb,
                       bool &changed) {

  vector<vector<int>> visited;

  int total = 0;

  // Initialise visited grid and count all traces
  for (const auto &row : pcb) {

    visited.emplace_back(row.size(), -1);

    for (char c : row) {
      if (c != '#') {
        total++;
      }
    }
  }

  if (total == 0) {
    return false;
  }

  int id = 0;

  // Investigate every separate confirmed path
  for (int y = 0; y < pcb.size(); y++) {
    for (int x = 0; x < pcb[y].size(); x++) {

      if (pcb[y][x] == '#' || visited[y][x] != -1) {
        continue;
      }

      auto path = followPath(directions, pcb, visited, x, y, id);

      // Only prevent a loop if it excludes some traces
      if (path.size() != static_cast<size_t>(total)) {

        bool closed = true;

        for (auto [cx, cy] : path) {

          int degree = 0;

          for (int d = 0; d < 4; d++) {

            int &state = directions[cy][cx][d];

            if (state == CONNECTED) {
              degree++;
            }

            // Only investigate unknown connections
            if (state != UNKNOWN) {
              continue;
            }

            int nx = cx + dx[d];
            int ny = cy + dy[d];

            if (getCell(pcb, nx, ny) == '#') {
              continue;
            }

            // Neighbour already belongs to this path
            // Connecting it would create a small loop
            if (visited[ny][nx] == id) {

              if (!setDirection(state, BLOCKED, changed)) {
                return false;
              }

              if (!setDirection(directions[ny][nx][opposite[d]], BLOCKED,
                                changed)) {
                return false;
              }
            }
          }

          // A closed loop has two connections at every tile
          if (degree != 2) {
            closed = false;
          }
        }

        // An isolated closed loop already exists
        if (closed) {
          return false;
        }
      }

      id++;
    }
  }

  return true;
}

// Solve all directions
bool solveDirections(Dirs &directions, const vector<vector<char>> &pcb) {

  // Keep making deductions until no progress is possible
  while (true) {

    bool changed = false;

    // Finish all local deductions first
    do {
      changed = false;

      if (!opposingDirectionCalc(directions, pcb, changed)) {
        return false;
      }

      if (!processDirections(directions, pcb, changed)) {
        return false;
      }

    } while (changed);

    // Apply the Part Two rule
    if (!preventSmallLoops(directions, pcb, changed)) {
      return false;
    }

    if (!changed) {
      break;
    }
  }

  // Find an unresolved direction
  // Prefer tiles with the fewest unknown directions
  int bx = -1;
  int by = -1;
  int bd = -1;
  int best = 5;

  for (int y = 0; y < pcb.size(); y++) {
    for (int x = 0; x < pcb[y].size(); x++) {

      if (pcb[y][x] == '#') {
        continue;
      }

      int unknown = 0;
      int first = -1;

      for (int d = 0; d < 4; d++) {

        if (directions[y][x][d] == UNKNOWN) {

          unknown++;

          if (first == -1) {
            first = d;
          }
        }
      }

      if (unknown > 0 && unknown < best) {
        bx = x;
        by = y;
        bd = first;
        best = unknown;
      }
    }
  }

  // No unknown directions remain
  // All local and single-circuit checks have passed
  if (bd == -1) {
    return true;
  }

  // Backtracking:
  // Try connecting the unknown direction.
  // If that fails, try blocking it.
  for (int state : {CONNECTED, BLOCKED}) {

    // Make a copy so the original isn't destroyed
    Dirs trial = directions;

    trial[by][bx][bd] = state;

    // Try solving with this assumption
    if (solveDirections(trial, pcb)) {
      directions = move(trial);
      return true;
    }
  }

  // Neither possibility worked
  return false;
}

// Solve Part Two and convert directions into pipe characters
bool solvePart2(vector<vector<char>> &pcb) {

  Dirs directions = initialiseDirections(pcb);

  if (!solveDirections(directions, pcb)) {
    return false;
  }

  // Convert completed directions into characters
  for (int y = 0; y < pcb.size(); y++) {
    for (int x = 0; x < pcb[y].size(); x++) {

      if (pcb[y][x] != '.') {
        continue;
      }

      for (char c : string("|-F7LJ")) {

        if (directions[y][x] == getDirections(c)) {
          pcb[y][x] = c;
          break;
        }
      }
    }
  }

  return true;
}

// ================= MAIN =================

int main() {

  auto inputs = parseFile("part1.txt");

  vector<vector<char>> pcb;

  for (const auto &line : inputs) {
    pcb.emplace_back(line.begin(), line.end());
  }

  // Part 1
  bool changed = true;

  while (changed) {

    changed = false;

    for (int j = 0; j < pcb.size(); j++) {
      for (int i = 0; i < pcb[j].size(); i++) {

        if (pcb[j][i] != '.') {
          continue;
        }

        char newchar = checkAll(i, j, pcb);

        if (newchar != '.') {
          pcb[j][i] = newchar;
          changed = true;
        }
      }
    }
  }

  cout << "Part 1:\n";

  printPCB(pcb);

  cout << "Total Score: " << calcScore(pcb) << '\n';

  // Part 2
  cout << "\nPart 2:\n";

  if (solvePart2(pcb)) {

    printPCB(pcb);

    cout << "Total Score: " << calcScore(pcb) << '\n';

  } else {
    cout << "No valid single circuit found.\n";
  }

  return 0;
}