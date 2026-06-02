cmake_minimum_required(VERSION 3.14)
project(ProjectD CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(codefab_lib
  src/tokenizer.cpp
  src/parser.cpp
  src/checker.cpp
  src/executor.cpp
)
target_include_directories(codefab_lib PUBLIC src)

add_executable(codefab src/shell.cpp)
target_link_libraries(codefab codefab_lib)

enable_testing()

foreach(name tokenizer parser checker executor integration)
  add_executable(test_${name} tests/test_${name}.cpp)
  target_link_libraries(test_${name} codefab_lib GTest::gtest_main)
  add_test(NAME test_${name} COMMAND test_${name})
endforeach()
