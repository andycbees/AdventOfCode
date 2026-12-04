#include <unordered_map>
#include <vector>
#include <algorithm>
#include <functional>
#include <utility>
#include <print>
#include "helpers.h"
#include <iostream>

int main()
{
    auto output = parseFile("part1.txt");

    std::unordered_map<int, int> counts;

    for (const auto& item : output)
    {
        counts[std::stoi(item)]++;
    }

    std::vector<std::pair<int, int>> sortedValues(
    counts.begin(),
    counts.end()
);

std::ranges::sort(
    sortedValues,
    std::greater{},
    &std::pair<int, int>::second
);

int multVal = 1;
int reverseMultVal = 1;
std::cout << "Top 3 most common values:\n";
for (int i = 0; i < 3 && i < sortedValues.size(); ++i)
{
    std::cout << sortedValues[i].first << ": " << sortedValues[i].second << " occurrences\n";
    multVal *= sortedValues[i].first;
    reverseMultVal *= sortedValues[sortedValues.size() - 1 - i].first;
}   
std::cout << "Product of top 3 most common values: " << multVal << "\n";
std::cout << "Product of bottom 3 least common values: " << reverseMultVal << "\n";
    return 0;
}