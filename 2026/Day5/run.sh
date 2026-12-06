#!/bin/bash

shopt -s nullglob
files=(day*.cpp)

if [ ${#files[@]} -eq 0 ]; then
    echo "Error: No day*.cpp file found."
    exit 1
fi

if [ ${#files[@]} -gt 1 ]; then
    echo "Error: Multiple day*.cpp files found."
    exit 1
fi

source="${files[0]}"
exe="${source%.cpp}"

echo "Compiling $source..."

g++ -std=c++23 -Wall -Wextra -g "$source" "../_Utils/helpers.cpp" -o "$exe"

if [ $? -ne 0 ]; then
    exit 1
fi

echo "Running $exe..."
echo

"./$exe"

read -r -p "Press Enter to continue..."
