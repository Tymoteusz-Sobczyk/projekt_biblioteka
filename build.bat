@echo off
set PATH=C:\msys64\ucrt64\bin;%PATH%

if not exist "build\build.ninja" (
    if exist "build\CMakeCache.txt" del /f /q "build\CMakeCache.txt"
    if exist "build\CMakeFiles" rmdir /s /q "build\CMakeFiles"
    if exist "build\_deps\wxwidgets-build" rmdir /s /q "build\_deps\wxwidgets-build"
    cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON || exit /b 1
)

cmake --build build