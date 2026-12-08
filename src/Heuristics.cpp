#include "Heuristics.h"
#include <limits>

int Heuristics::selectNextCourseMRV(
    const std::vector<Assignment>& assignments,
    const std::vector<std::vector<SlotRoom>>& domains,
    const ConflictGraph& graph
) {
    int bestCourse = -1;
    size_t minDomainSize = std::numeric_limits<size_t>::max();
    int maxUnassignedDegree = -1;

    int n = static_cast<int>(assignments.size());
    for (int i = 0; i < n; ++i) {
        if (assignments[i].assigned) continue;

        size_t domSize = domains[i].size();
        int unassignedDeg = 0;
        for (int neighbor : graph.getNeighbors(i)) {
            if (!assignments[neighbor].assigned) {
                ++unassignedDeg;
            }
        }

        if (domSize < minDomainSize ||
            (domSize == minDomainSize && unassignedDeg > maxUnassignedDegree)) {
            minDomainSize = domSize;
            maxUnassignedDegree = unassignedDeg;
            bestCourse = i;
        }
    }
    return bestCourse;
}
