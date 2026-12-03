#!/usr/bin/env sh
# Builds the whole project and starts it.  Usage:  ./run.sh   (or: sh run.sh)
set -e
cd "$(dirname "$0")"

if command -v g++ >/dev/null 2>&1; then
    CXX=g++
elif command -v clang++ >/dev/null 2>&1; then
    CXX=clang++
else
    echo "[ERROR] No C++ compiler found. Install g++ or clang++ and run this again."
    exit 1
fi

mkdir -p build
echo "Building the project with $CXX..."
$CXX -std=c++17 -Wall -Iinclude src/*.cpp src/utils/*.cpp tests/*.cpp -o build/algorithms_project

echo "Build OK. Starting the program..."
./build/algorithms_project
