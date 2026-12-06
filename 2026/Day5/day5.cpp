#include "../_Utils/helpers.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <print>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int Ap(int i, int input) {
  string inputstring = to_string(input);
  string intstring = to_string(i);
  string newstring = inputstring + intstring;
  return stoi(newstring);
}

int mult(int i, int input) { return i * input; }

int divi(int i, int input) { return input / i; }

int repl(int i, int i2, int input) {
  string s = to_string(input);
  replace(s.begin(), s.end(), '0' + i, '0' + i2);
  return stoi(s);
}

int octa(int input) {
  ostringstream ss;
  ss << oct << input;
  return stoi(ss.str());
}

int bksp(int input) { return input / 10; }

int performOperations(vector<string> ops, int input) {
  for (string opin : ops) {
    int outint;
    string op = opin.substr(1, opin.length() - 2);
    if (op.find("*") != string::npos) {
      int newint = stoi(op.substr(1));
      outint = mult(newint, input);
    } else if (op.find("/") != string::npos) {
      int newint = stoi(op.substr(1));
      outint = divi(newint, input);
    } else if (op.find("->") != string::npos) {
      size_t pos = op.find("->");

      int from = stoi(op.substr(0, pos));
      int to = stoi(op.substr(pos + 2));

      outint = repl(from, to, input);
    } else if (op == "oct") {
      outint = octa(input);
    } else if (op == "bksp") {
      outint = bksp(input);
    } else {
      outint = Ap(stoi(op), input);
    }

    input = outint;
  }

  return input;
}

int singleOp(string opin, int input) {
  int outint;
  string op = opin.substr(1, opin.length() - 2);
  if (op.find("*") != string::npos) {
    int newint = stoi(op.substr(1));
    outint = mult(newint, input);
  } else if (op.find("/") != string::npos) {
    int newint = stoi(op.substr(1));
    outint = divi(newint, input);
  } else if (op.find("->") != string::npos) {
    size_t pos = op.find("->");

    int from = stoi(op.substr(0, pos));
    int to = stoi(op.substr(pos + 2));

    outint = repl(from, to, input);
  } else if (op == "oct") {
    outint = octa(input);
  } else if (op == "bksp") {
    outint = bksp(input);
  } else {
    outint = Ap(stoi(op), input);
  }
  return outint;
}

vector<string> split(string input) {
  istringstream ss(input);
  vector<string> words;
  string word;

  while (ss >> word) {
    words.push_back(word);
  }

  return words;
}

vector<string> generatePerms(int maxlength, string input) {
  if (maxlength < 1) {
    return {};
  }

  vector<string> buttons = split(input);
  vector<string> outlist = buttons;

  if (maxlength == 1) {
    return outlist;
  }

  for (int i = 2; i <= maxlength; i++) {
    vector<string> newoutlist;

    for (string op : outlist) {
      for (string but : buttons) {
        newoutlist.push_back(op + " " + but);
      }
    }

    outlist = newoutlist;
  }

  return outlist;
}

int main() {
  auto inputs = parseFile("part1.txt");
  int maxlength = 3;
  vector<string> operations = generatePerms(maxlength, inputs[0]);
  vector<pair<int, string>> outvals;
  int count = 0;
  vector<int> inttracker;

  for (string op : operations) {
    vector<string> opslist = split(op);
    int outputval = performOperations(opslist, 0);

    if (find(inttracker.begin(), inttracker.end(), outputval) ==
        inttracker.end()) {
      inttracker.push_back(outputval);
      outvals.push_back({outputval, op});
      count += outputval;
    }
  }

  cout << "Part 1: " << count << endl;

  vector<string> buttons = split(inputs[0]);
  vector<int> visitedInts = {0};
  vector<int> currentExplores = {0};
  bool unsolvedvals = true;
  while (unsolvedvals) {
    vector<int> newExplore;
    if (currentExplores.size() < 1) {
      unsolvedvals = false;
    }
    for (int explore : currentExplores) {
      for (string op : buttons) {
        int newInt = singleOp(op, explore);
        if (find(visitedInts.begin(), visitedInts.end(), newInt) ==
                visitedInts.end() &&
            newInt < 10000) {
          visitedInts.push_back(newInt);
          newExplore.push_back(newInt);
        }
      }
    }
    currentExplores = newExplore;
  }
  int count2 = 0;
  for (int num : visitedInts) {
    count2 += num;
  }
  cout << "Part 2: " << count2 << endl;
}