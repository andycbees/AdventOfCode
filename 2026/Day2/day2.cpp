#include "../_Utils/helpers.h"
#include <iostream>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int part1(const vector<char> &inputString) {

  string searchString = "roygbv";
  int currPos = 0;
  int currIndex = 0;
  int length = searchString.length();

  for (char item : inputString) {

    auto found = searchString.find(item);

    if (found == string::npos) {
      cerr << "Invalid character: " << item << "\n";
      return -1;
    }

    int newIndex = static_cast<int>(found);

    int distance = (newIndex - currIndex + length) % length;

    if (distance == 0) {
      distance = length;
    }

    currPos += distance;
    currIndex = newIndex;
  }

  println("{}", currPos);
  return currPos;
}

int main() {

  auto output = parseFile("part1.txt");

  if (output.empty()) {
    return 1;
  }

  vector<char> program(output[0].begin(), output[0].end());

  println("Part 1:");
  part1(program);

  println("Part 2:");

  unordered_map<char, int> counts;

  for (char item : program) {
    counts[item]++;
  }

  string ordering = "rvbgyo";
  vector<char> result;

  for (char item : ordering) {
    result.insert(result.end(), counts[item], item);
  }

  part1(result);

  return 0;
}