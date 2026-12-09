cmake\_minimum\_required(VERSION 3.14) 
project(ExamScheduler LANGUAGES CXX) 
set(CMAKE\_CXX\_STANDARD 17) 
set(CMAKE\_CXX\_STANDARD\_REQUIRED ON) 
include\_directories(include) 
add\_executable(exam\_scheduler 
src/main.cpp 
src/ConflictGraph.cpp 
src/Heuristics.cpp 
src/Scheduler.cpp 
src/IOHandler.cpp 
) 
add\_executable(test\_scheduler 
tests/test\_scheduler.cpp 
src/ConflictGraph.cpp 
src/Heuristics.cpp 
src/Scheduler.cpp 
src/IOHandler.cpp 
)
