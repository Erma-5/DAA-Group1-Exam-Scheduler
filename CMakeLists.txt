cmake_minimum_required(VERSION 3.14)
project(ExamScheduler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(exam_scheduler
    src/main.cpp
    src/ConflictGraph.cpp
    src/Heuristics.cpp
    src/Scheduler.cpp
    src/IOHandler.cpp
)

add_executable(test_scheduler
    tests/test_scheduler.cpp
    src/ConflictGraph.cpp
    src/Heuristics.cpp
    src/Scheduler.cpp
    src/IOHandler.cpp
)
