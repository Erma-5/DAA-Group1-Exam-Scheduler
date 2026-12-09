# Course Timetable / Exam Scheduling System Using Backtracking

**Group One — Design and Analysis of Algorithm (G3 CS)**

## 1. Data Structures Used
1. **Conflict Matrix (`std::vector<std::vector<bool>>`)**:
   - Stores a symmetric $V \times V$ boolean matrix where `conflictMatrix[i][j] == true` if courses $i$ and $j$ share at least one student.
   - **Time Complexity:** $O(1)$ conflict lookup during Forward Checking and validation.
   - **Space Complexity:** $O(V^2)$.
2. **Adjacency List (`std::vector<std::vector<int>>`)**:
   - Stores only conflicting neighbors for each course.
   - **Advantage:** Degree heuristic calculation iterates in $O(\text{deg}(v))$ instead of $O(V)$.
3. **Domain Table (`std::vector<std::vector<SlotRoom>>`)**:
   - Tracks valid `(timeSlot, room)` pairs remaining for each unassigned course.

## 2. Algorithm & Heuristics
- **Backtracking:** Recursively assigns `(slot, room)` pairs to courses and backtracks when no valid assignment remains.
- **Forward Checking:** Immediately prunes conflicting `(slot, room)` pairs from unassigned neighbors' domains after each assignment. If any domain becomes empty, it backtracks immediately without exploring deeper.
- **MRV (Most-Constrained-Variable) + Degree Heuristic:** Always selects the unassigned course with the fewest remaining valid `(slot, room)` options, breaking ties by selecting the course with the most unassigned conflicting neighbors.

## 3. Scalability Analysis
- **Worst-Case Time Complexity:** $O((S \cdot R)^V)$ where $V$ is the number of courses, $S$ is the number of time slots, and $R$ is the number of rooms.
- **Practical Scalability:** Forward Checking + MRV dramatically prunes the search tree on sparse and moderately dense conflict graphs, solving 15–30+ course instances in milliseconds. For very dense graphs (many shared students), increasing $S$ or $R$ reduces backtracking exponentially.
