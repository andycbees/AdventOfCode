#include "../_Utils/helpers.h"
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

string passwordAlgo(string seed, int length) {
  string outseed = seed;

  for (int i = 0; i < length && outseed.length() < length; i++) {
    string newstring = outseed.substr(i, i + 1);
    reverse(newstring.begin(), newstring.end());
    outseed += newstring;
  }

  return outseed;
}

long long calcStep(long long length, int seedLen) {
  long long n = ceil((sqrt(1 + 8 * (length - seedLen)) - 1) / 2);
  return n;
}

long long calcLength(long long step, int seedLen) {
  return seedLen + step * (step + 1) / 2;
}

long long calcPrePos(int length, int curPos, long long step) {
  return length + step - curPos;
}

char calcOriginal(const string &seed, long long id) {
  if (id <= seed.length()) {
    return seed[id - 1];
  }

  long long step = calcStep(id, seed.length());
  long long fullLength = calcLength(step, seed.length());
  long long prevId = calcPrePos(fullLength, id, step);

  return calcOriginal(seed, prevId);
}

string part2(string seed, long long start, long long length) {
  string pass = "";

  for (long long i = start; i < start + length; i++) {
    pass += calcOriginal(seed, i);
  }

  return pass;
}

int main() {

  string seed = "gsvckrtf";
  int start = 1476;
  int len = 16;

  string pass = passwordAlgo(seed, start + len);
  cout << pass.substr(start - 1, len) << endl;

  //   long long start2 = 100000000001476;
  //   long long len2 = 16;

  //   seed = "abcde";
  long long start2 = 100000000001476;
  long long len2 = 16;

  cout << "Part 2: " << part2(seed, start2, len2) << endl;
}
