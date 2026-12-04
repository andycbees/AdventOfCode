@echo off

g++ -std=c++23 -Wall -Wextra -g day1.cpp helpers.cpp -o day1.exe -lstdc++exp
if errorlevel 1 exit /b 1

day1.exe

pause