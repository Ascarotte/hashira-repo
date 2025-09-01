# Set the minimum required version of CMake and project details
cmake_minimum_required(VERSION 3.14)
project(cpp-solver CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include FetchContent to download dependencies from GitHub
include(FetchContent)

# Dependency 1: nlohmann/json for JSON parsing
FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.2
)
FetchContent_MakeAvailable(json)

# Dependency 2: BigInt for large number arithmetic
FetchContent_Declare(
  BigInt
  GIT_REPOSITORY https://github.com/calccrypto/BigInt.git
  GIT_TAG        master
)
FetchContent_MakeAvailable(BigInt)

# Create the final executable program from our source file
add_executable(solver main.cpp)

# Link the downloaded libraries to our program
target_include_directories(solver PUBLIC
  ${json_SOURCE_DIR}/include
  ${BigInt_SOURCE_DIR}
)