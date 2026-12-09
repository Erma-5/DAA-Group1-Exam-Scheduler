#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "Models.h"
#include "ConflictGraph.h"
#include <vector>

struct SolverStats {
    long long nodesExplored = 0;
    long long backtracks = 0;
    double elapsedMs = 0.0;
    bool solved = false;
};

class Scheduler {
private:
    std::vector<Course> courses;
    std::vector<Room> rooms;
    std::vector<TimeSlot> slots;
    ConflictGraph graph;

    std::vector<Assignment> assignments;
    std::vector<std::vector<SlotRoom>> domains;
    SolverStats stats;

    void initializeDomains();
    bool backtrack(int assignedCount);
    bool forwardCheckAndPrune(
        int courseId,
        const SlotRoom& choice,
        std::vector<std::pair<int, SlotRoom>>& prunedLog
    );
    void restoreDomains(const std::vector<std::pair<int, SlotRoom>>& prunedLog);

public:
    Scheduler(
        const std::vector<Course>& courses,
        const std::vector<Room>& rooms,
        const std::vector<TimeSlot>& slots,
        const ConflictGraph& graph
    );

    bool solve();
    const std::vector<Assignment>& getAssignments() const { return assignments; }
    const SolverStats& getStats() const { return stats; }
};

#endif // SCHEDULER_H
