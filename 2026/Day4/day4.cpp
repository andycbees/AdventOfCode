#include "../_Utils/helpers.h"
#include <iostream>
#include <string>
#include <utility>

using namespace std;

pair<int, string> getInstruction(const string& seq) {

    for (size_t len = 1; len <= seq.length(); len++) {

        string pattern(len, '?');
        bool valid = true;

        for (size_t i = 0; i < seq.length(); i++) {

            if (seq[i] == '?') {
                continue;
            }

            size_t index = i % len;

            if (pattern[index] == '?') {
                pattern[index] = seq[i];
            } else if (pattern[index] != seq[i]) {
                valid = false;
                break;
            }
        }

        if (valid) {
            for (char& c : pattern) {
                if (c == '?') {
                    c = 'r';
                }
            }

            return {static_cast<int>(len), pattern};
        }
    }

    return {0, ""};
}

int main() {
    auto inputs = parseFile("part1.txt");

    int runningCount = 0;

    for (const string& item : inputs) {
        auto [count, pattern] = getInstruction(item);
        runningCount += count;
    }

    cout << "Total: " << runningCount << endl;

    string part2;

    for (string line : inputs){
      part2 += line;
    }

    auto [count, pattern] = getInstruction(part2);

    cout << "Total 2: " << count << endl;



    return 0;
}