#include "../_Utils/helpers.h"
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int squareCheck(int x, int y, int d, vector<string> &coords, int lenX, int lenY,
                char idfy) {
  if (x + d >= lenX || y + d >= lenY) {
    return 0;
  }
  int x2 = x + d;
  int y2 = y + d;

  // check if for corners of sqaure are all idfy symbol, if any arent then
  if (coords[y][x] != idfy || coords[y][x2] != idfy || coords[y2][x] != idfy ||
      coords[y2][x2] != idfy) {
    return 0;
  } else {
    return 1;
  }
}

int intIsSquare(int x1, int y1, int x2, int y2, vector<string> &coords,
                int lenX, int lenY, char idfy) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  if (x1 - dy >= lenX || x1 - dy < 0 || y1 + dx >= lenY || y1 + dx < 0 ||
      x2 - dy >= lenX || x2 - dy < 0 || y2 + dx >= lenY || y2 + dx < 0) {
    return 0;
  }
  char pos1 = coords[y1 + dx][x1 - dy];
  char pos2 = coords[y2 + dx][x2 - dy];
  if (pos1 != idfy || pos2 != idfy) {
    return 0;
  } else {
    return 1;
  }
}

int rotSquareCheck(int x, int y, vector<string> &coords, int lenX, int lenY,
                   char idfy) {

  int squareCount = 0;
  for (int i = 1; x + i < lenX; i++) {
    for (int j = 0; y + j < lenY; j++) {
      if (coords[y + j][x + i] == idfy) {

        if (intIsSquare(x, y, x + i, y + j, coords, lenX, lenY, idfy)) {
          squareCount++;
        }
      }
    }
  }
  return squareCount;
}

int main() {
  auto coords = parseFile("part1.txt");
  int i = 0;
  int j = 0;

  for (const auto &line : coords) {

    if (line.empty()) {
      continue;
    }

    for (const auto &c : line) {
      coords[i][j] = c;
      j++;
    }
    i++;
    j = 0;
  }

  // for (const auto &[pos, c] : coords) {
  //   cout << pos.first << ", " << pos.second << " -> " << c << endl;
  // }
  int squareCount = 0;
  int L = 0;
  for (const auto &line : coords) {
    int d = line.length();
    for (int k = 0; k < d; k++) {
      for (int d2 = 1; d2 < d; d2++) {
        if (squareCheck(k, L, d2, coords, d, d, '#')) {
          squareCount++;
        }
      }
    }
    L++;
  }

  int lenY = static_cast<int>(coords.size());
  int lenX = static_cast<int>(coords[0].length());

  int rotSquareCount = 0;
  for (int i = 0; i < lenX; i++) {
    for (int j = 0; j < lenY; j++) {
      if (coords[j][i] == '#') {
        rotSquareCount += rotSquareCheck(i, j, coords, lenX, lenY, '#');
      }
    }
  }

  cout << "Total squares found: " << squareCount << endl;
  cout << "Total rotated squares found: " << rotSquareCount << endl;
}
