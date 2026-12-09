
# Group One — Course Timetable / Exam Scheduling System (DAA Mini Project)

**Course:** Design and Analysis of Algorithm (G3 CS) — Arba Minch University (AMiT)  
**Topic:** Question 9 — Course Timetable / Exam Scheduling System Using Backtracking  
**Instructor Collaborator:** `yitulema@gmail.com`

## Group 1 Members

| No | Name | ID Number |
| :-: | :--- | :--- |
| 1 | Ermias Gesgis | NSR/310/16 |
| 2 | Naod Teshale | NSR/752/16 |
| 3 | Frew Kusso | NSR/383/16 |
| 4 | Nuhamin Dagne | NCSR/791/16 |
| 5 | Samrawit Desalegn | NSR/1512/16 |
| 6 | Haimanot Nigatu | NSR/1334/16 |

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
