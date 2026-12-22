@echo off
setlocal enabledelayedexpansion

echo === Building matrix.exe ===
g++ -std=c++20 -Wall -Wextra src/*.cpp -o matrix.exe
if errorlevel 1 (
    echo [ERROR] Build failed for matrix.exe
    exit /b 1
)

if not exist build_tests mkdir build_tests

for %%f in (tests\test_*.cpp) do (
    set "name=%%~nf"
    echo === Building !name! ===
    g++ -std=c++20 -Wall -Wextra "%%f" src/matrix_*.cpp -o "build_tests\!name!.exe"
    if errorlevel 1 (
        echo [ERROR] Build failed for !name!
        exit /b 1
    )
    echo === Running !name! ===
    "build_tests\!name!.exe"
    if errorlevel 1 (
        echo [ERROR] Test failed: !name!
        exit /b 1
    )
)

echo === All builds and unit tests passed! ===
endlocal
