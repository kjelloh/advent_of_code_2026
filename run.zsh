# cmake -S . -B build
# cmake --build build && ./build/day_9 "$@"
clang++ -std=c++23 -O2 -g src/day_9.cpp -o build/day_9 && ./build/day_9 "$@"

