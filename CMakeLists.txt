cmake_minimum_required(VERSION 3.14)

project(AOC_2026)

# GoogleTest requires at least C++17
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/d8a8cd5ba501883131dfe41e39ee33759371b6e0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

foreach(DAY IN ITEMS 0 1 2 3 4 5 6 7 8 9 10 11 12)
add_executable(
  day_${DAY}
  src/day_${DAY}.cpp
)
target_link_libraries(
  day_${DAY}
  GTest::gtest_main
)
endforeach()

include(GoogleTest)
