#include "../_Utils/helpers.h"
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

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

  // Order: above, right, below, left
  static const string connecting[] = {"F7|", "7J-", "LJ|", "FL-"};

  static const string nonConnecting[] = {"#JL-", "#FL|", "#F7-", "#7J|"};

  int connected = 0;
  int blocked = 0;

  for (int d = 0; d < 4; d++) {
    char c = neighbours[d];

    // Dots are unknown
    if (c == '.') {
      continue;
    }

    if (needsConnection[d]) {
      // Reject incompatible connections
      if (connecting[d].find(c) == string::npos) {
        return false;
      }

      connected++;
    } else {
      // Reject unwanted connections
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

long long calcScore(const vector<vector<char>> &pcb) {
  long long runningCount = 0;

  for (int j = 0; j < pcb.size(); j++) {
    for (int i = 0; i < pcb[j].size(); i++) {
      char currChar = pcb[j][i];
      int base = 0;

      switch (currChar) {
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
      default:
        base = 0;
        break;
      }

      long long mult = 1 + j + i * 1000LL;
      runningCount += base * mult;
    }
  }

  return runningCount;
}

int main() {
  auto inputs = parseFile("part1.txt");
  vector<vector<char>> pcb;

  for (const auto &line : inputs) {
    vector<char> newline;

    for (char c : line) {
      newline.push_back(c);
    }

    pcb.push_back(newline);
  }

  // Part 1
  bool changed = true;
  int holdingCount = 0;
  while (changed) {
    changed = false;

    for (int j = 0; j < pcb.size(); j++) {
      for (int i = 0; i < pcb[j].size(); i++) {

        // Only check empty spaces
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
    if (changed == false && holdingCount < 3) {
      holdingCount += 1;
      changed = true;
    }
  }

  // Print final PCB
  for (const auto &row : pcb) {
    for (char c : row) {
      cout << c;
    }
    cout << '\n';
  }

  cout << "Total Score: " << calcScore(pcb) << endl;
  return 0;
}