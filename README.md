
# Group One — Course Timetable / Exam Scheduling System (DAA Mini Project)

**Course:** Design and Analysis of Algorithm (G3 CS) — Arba Minch University (AMiT)  
**Topic:** Question 9 — Course Timetable / Exam Scheduling System Using Backtracking  
**Instructor Collaborator:** `yitulema@gmail.com`

## Build & Run

### Using CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
./exam_scheduler ../data/small_test.txt
./test_scheduler
```

### Using g++ Directly
```bash
g++ -std=c++17 -Iinclude src/main.cpp src/ConflictGraph.cpp src/Heuristics.cpp src/Scheduler.cpp src/IOHandler.cpp -o exam_scheduler
./exam_scheduler data/small_test.txt
```
