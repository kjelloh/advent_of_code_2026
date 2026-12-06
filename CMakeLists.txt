set(DAY 0)

cmake_minimum_required(VERSION 3.14)
project(day_${DAY})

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

add_executable(
  day_${DAY}
  src/day_${DAY}.cpp
)
target_link_libraries(
  day_${DAY}
  GTest::gtest_main
)

include(GoogleTest)
# gtest_discover_tests(day_${DAY})