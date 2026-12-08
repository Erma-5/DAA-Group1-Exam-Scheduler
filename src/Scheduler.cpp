#include "Scheduler.h"
#include "Heuristics.h"
#include <algorithm>
#include <chrono>

Scheduler::Scheduler(
    const std::vector<Course>& courses,
    const std::vector<Room>& rooms,
    const std::vector<TimeSlot>& slots,
    const ConflictGraph& graph
) : courses(courses), rooms(rooms), slots(slots), graph(graph) {
    int n = static_cast<int>(courses.size());
    assignments.resize(n);
    for (int i = 0; i < n; ++i) {
        assignments[i].courseId = i;
    }
    initializeDomains();
}

void Scheduler::initializeDomains() {
    int n = static_cast<int>(courses.size());
    domains.assign(n, {});
    for (int i = 0; i < n; ++i) {
        for (const auto& s : slots) {
            for (const auto& r : rooms) {
                if (r.capacity >= courses[i].enrolledCount) {
                    domains[i].push_back({s.id, r.id});
                }
            }
        }
    }
}

bool Scheduler::forwardCheckAndPrune(
    int courseId,
    const SlotRoom& choice,
    std::vector<std::pair<int, SlotRoom>>& prunedLog
) {
    int n = static_cast<int>(courses.size());

    // 1. Prune (slotId, roomId) from all unassigned courses (no room double-booking)
    for (int other = 0; other < n; ++other) {
        if (other == courseId || assignments[other].assigned) continue;

        auto& dom = domains[other];
        for (auto it = dom.begin(); it != dom.end(); ) {
            bool sameRoomAndSlot = (it->slotId == choice.slotId && it->roomId == choice.roomId);
            bool conflictSameSlot = (it->slotId == choice.slotId && graph.hasConflict(courseId, other));

            if (sameRoomAndSlot || conflictSameSlot) {
                prunedLog.push_back({other, *it});
                it = dom.erase(it);
            } else {
                ++it;
            }
        }

        if (dom.empty()) {
            return false; // Domain wipeout -> trigger backtrack
        }
    }
    return true;
}

void Scheduler::restoreDomains(const std::vector<std::pair<int, SlotRoom>>& prunedLog) {
    for (const auto& entry : prunedLog) {
        domains[entry.first].push_back(entry.second);
    }
}

bool Scheduler::backtrack(int assignedCount) {
    if (assignedCount == static_cast<int>(courses.size())) {
        return true;
    }

    int nextCourse = Heuristics::selectNextCourseMRV(assignments, domains, graph);
    if (nextCourse == -1 || domains[nextCourse].empty()) {
        ++stats.backtracks;
        return false;
    }

    // Copy current domain to iterate safely while pruning
    std::vector<SlotRoom> candidates = domains[nextCourse];
    for (const auto& choice : candidates) {
        ++stats.nodesExplored;
        assignments[nextCourse].slotId = choice.slotId;
        assignments[nextCourse].roomId = choice.roomId;
        assignments[nextCourse].assigned = true;

        std::vector<std::pair<int, SlotRoom>> prunedLog;
        if (forwardCheckAndPrune(nextCourse, choice, prunedLog)) {
            if (backtrack(assignedCount + 1)) {
                return true;
            }
        } else {
            ++stats.backtracks;
        }

        restoreDomains(prunedLog);
        assignments[nextCourse].assigned = false;
        assignments[nextCourse].slotId = -1;
        assignments[nextCourse].roomId = -1;
    }

    ++stats.backtracks;
    return false;
}

bool Scheduler::solve() {
    auto start = std::chrono::high_resolution_clock::now();
    stats = SolverStats{};
    stats.solved = backtrack(0);
    auto end = std::chrono::high_resolution_clock::now();
    stats.elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();
    return stats.solved;
}
