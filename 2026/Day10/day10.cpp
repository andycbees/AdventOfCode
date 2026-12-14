#include "../_Utils/helpers.h"
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

vector<vector<string>> splitRegions(vector<string> input) {
  vector<vector<string>> regions;
  vector<string> currVec;
  for (auto line : input) {
    if (line.length() == 0) {
      regions.push_back(currVec);
      currVec = {};
    } else {
      currVec.push_back(line);
    }
  }
  regions.push_back(currVec);
  return regions;
}

void printregions(vector<vector<string>> regions) {
  int count = 0;
  for (auto item : regions) {
    cout << "Region: " << count << endl;
    for (string line : item) {
      cout << line << endl;
    }
    count += 1;
  }
}
// -----Part 1 ----------------

array<int, 4> checkMoveableDirections(int x, int y,
                                      const vector<string> &region) {
  int up = 0;
  int down = 0;
  int left = 0;
  int right = 0;

  if (x > 0) {
    if (region[y][x - 1] == '.' || region[y][x - 1] == 'S') {
      left = 1;
    }
  }

  if (x < region[y].length() - 1) {
    if (region[y][x + 1] == '.' || region[y][x + 1] == 'S') {
      right = 1;
    }
  }

  if (y > 0) {
    if (region[y - 1][x] == '.' || region[y - 1][x] == 'S') {
      up = 1;
    }
  }

  if (y < region.size() - 1) {
    if (region[y + 1][x] == '.' || region[y + 1][x] == 'S') {
      down = 1;
    }
  }

  return {up, down, left, right};
}

vector findAtCoords(){}

vector<string> shortestPath(vector<string> region, int x, int y) {}

int main() {
  auto inputs = parseFile("part1.txt");
  vector<vector<string>> Regions = splitRegions(inputs);
  printregions(Regions);
}
