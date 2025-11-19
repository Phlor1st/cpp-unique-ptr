cmake_minimum_required(VERSION 3.20)
project(task2)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

add_subdirectory(googletest)

add_executable(task2
        src/main.cpp
        src/uniq_ptr.cpp
)

# Тесты
add_executable(tests
        tests/tests.cpp
        src/uniq_ptr.cpp
)

target_link_libraries(tests
        gtest
        gtest_main
        pthread
)

target_link_libraries(task2 pthread)