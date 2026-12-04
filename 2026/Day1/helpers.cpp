#include "helpers.h"
#include <iostream>
#include <fstream>

std::vector<std::string> parseFile(const std::string& filename)
{
    std::ifstream file(filename);
    std::vector<std::string> lines;
    std::string line;

    if (!file.is_open())
    {
        std::cerr << "Failed to open input file\n";
        return {};
    }

    while (std::getline(file, line))
    {
        lines.push_back(line);
    }

    return lines;
}
