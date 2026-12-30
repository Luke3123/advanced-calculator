cmake_minimum_required(VERSION 3.16)
project(Calculator CXX)

set(CMAKE_CXX_STANDARD 17)
if(MSVC)
  add_compile_options(/utf-8 /W4)
endif()

add_executable(calculator main.cpp calculator.cpp)
add_executable(tests tests.cpp calculator.cpp)

enable_testing()
add_test(NAME tests COMMAND tests)
