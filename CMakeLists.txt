cmake_minimum_required(VERSION 4.2)
project(Laba_3)

set(CMAKE_CXX_STANDARD 11)

set(LABA_2_PATH "/Users/maria_user/CLionProjects/Laba_2_sv")

add_executable(Laba_3
        source/main.cpp
        tests/testsQueue.cpp
        headers/LinearContainer.h
        tests/testsStack.cpp
        headers/Deque.h
        tests/testsDeque.cpp
        headers/vector.h
        tests/testsVector.cpp
)

target_include_directories(Laba_3 PRIVATE
        "${LABA_2_PATH}/headers"
        "${CMAKE_CURRENT_SOURCE_DIR}/headers")
