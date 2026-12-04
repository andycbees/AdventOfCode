@echo off
setlocal

set "source="

for %%f in (day*.cpp) do (
    if defined source (
        echo Error: Multiple day*.cpp files found.
        pause
        exit /b 1
    )
    set "source=%%f"
)

if not defined source (
    echo Error: No day*.cpp file found.
    pause
    exit /b 1
)

for %%f in ("%source%") do set "exe=%%~nf.exe"

echo Compiling %source%...

g++ -std=c++23 -Wall -Wextra -g "%source%" "../_Utils/helpers.cpp" -o "%exe%" -lstdc++exp

if errorlevel 1 (
    pause
    exit /b 1
)

echo Running %exe%...
echo.

".\%exe%"

pause