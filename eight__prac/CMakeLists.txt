cmake_minimum_required(VERSION 3.14)
project(Practice8)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(student_lib student.cpp student_list.cpp)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE student_lib)

enable_testing()
add_executable(unit_tests tests.cpp)
target_link_libraries(unit_tests PRIVATE student_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)