#include "helpers.h"
#include <fstream>
#include <iostream>

std::vector<std::string> parseFile(const std::string &filename) {
  std::ifstream file(filename);
  std::vector<std::string> lines;
  std::string line;

  if (!file.is_open()) {
    std::cerr << "Failed to open input file\n";
    return {};
  }

  while (std::getline(file, line)) {
    lines.push_back(line);
  }

  return lines;
}

void printvs(std::vector<std::string> input) {
  for (std::string item : input) {
    std::cout << "[" << item << "], ";
  }
  std::cout << std::endl;
}