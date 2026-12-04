#include "../_Utils/helpers.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <print>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

bool checkRepeating(string pattern, string seq) {

  string newString;
  for (int i = 0; i < seq.length(); i++) {
    newString += pattern[i % pattern.length()];
  }

  int index = 0;
  for (char c : newString) {
    if (c != seq[index] && seq[index] != '?') {
      return false;
    }
    index++;
  }
  return true;
}

vector<string> getPermutations(string root, string extra = "") {
  vector<string> permutations;

  auto generate = [&](string s) {
    sort(s.begin(), s.end());

    do {
      permutations.push_back(s);
    } while (next_permutation(s.begin(), s.end()));
  };

  if (extra.empty()) {
    generate(root);
  } else {
    for (char c : extra) {
      generate(root + c);
    }
  }

  return permutations;
}

pair<int, string> getInstructiion(string seq) {

  if (all_of(seq.begin(), seq.end(), [](char c) { return c == '?'; })) {
    return {1, "A"};
  }

  string root = "";
  int count = 0;
  string winningstring = "";
  for (char c : seq) {
    if (c != '?' && root.find(c) == string::npos) {
      root += c;
    }
  }
  bool foundPattern = false;
  vector<string> toCheck = getPermutations(root, "");
  while (!foundPattern) {
    vector<string> newChecks;
    for (string check : toCheck) {
      if (checkRepeating(check, seq)) {
        winningstring = check;
        count = check.length();
        foundPattern = true;
      }
      for (char c : root) {
        vector<string> perms = getPermutations(check, string(1, c));
        newChecks.insert(newChecks.end(), perms.begin(), perms.end());
      }
    }
    toCheck = newChecks;
  }

  return {count, winningstring};
}

int main() {
  auto inputs = parseFile("part1.txt");

  int runningCount = 0;
  for (string item : inputs) {
    pair<int, string> out = getInstructiion(item);
    runningCount += out.first;
  }
  cout << "Total: " << runningCount << endl;
}
