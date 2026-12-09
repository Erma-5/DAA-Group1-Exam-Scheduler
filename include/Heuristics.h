#ifndef HEURISTICS_H
#define HEURISTICS_H

#include "Models.h"
#include "ConflictGraph.h"
#include <vector>

class Heuristics {
public:
    // Selects the unassigned course with Minimum Remaining Values (MRV).
    // Tie-breaker: highest degree among unassigned neighbors (Degree Heuristic).
    static int selectNextCourseMRV(
        const std::vector<Assignment>& assignments,
        const std::vector<std::vector<SlotRoom>>& domains,
        const ConflictGraph& graph
    );
};

#endif // HEURISTICS_H
